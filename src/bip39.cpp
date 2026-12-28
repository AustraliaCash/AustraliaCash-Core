// Copyright (c) 2026 The AustraliaCash developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <bip39.h>

#include <crypto/hmac_sha512.h>
#include <crypto/sha256.h>
#include <crypto/utf8proc.h>
#include <support/allocators/secure.h>
#include <support/cleanse.h>
#include <logging.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

#include <bip39_english.h>

namespace {
constexpr size_t WORD_COUNT = sizeof(BIP39_ENGLISH_WORDS) / sizeof(BIP39_ENGLISH_WORDS[0]);
constexpr unsigned int PBKDF2_ROUNDS = 2048;

struct CleanString {
    std::string value;
    ~CleanString() { if (!value.empty()) memory_cleanse(value.data(), value.size()); }
};

struct CleanBuffer {
    std::array<unsigned char, 64> value{};
    ~CleanBuffer() { memory_cleanse(value.data(), value.size()); }
};

bool NormalizeNFKD(const std::string& input, CleanString& output)
{
    // ASCII is already in NFKD. Avoid calling utf8proc for the English BIP39
    // word list and the common empty passphrase.
    if (std::all_of(input.begin(), input.end(), [](unsigned char c) { return c < 0x80; })) {
        output.value = input;
        return true;
    }

    utf8proc_uint8_t* normalized{nullptr};
    const utf8proc_ssize_t length = utf8proc_map(
        reinterpret_cast<const utf8proc_uint8_t*>(input.data()),
        static_cast<utf8proc_ssize_t>(input.size()), &normalized,
        UTF8PROC_STABLE | UTF8PROC_DECOMPOSE | UTF8PROC_COMPAT | UTF8PROC_REJECTNA);
    if (length < 0 || normalized == nullptr) {
        if (normalized) utf8proc_free(normalized);
        return false;
    }
    output.value.assign(reinterpret_cast<const char*>(normalized), static_cast<size_t>(length));
    memory_cleanse(normalized, static_cast<size_t>(length));
    utf8proc_free(normalized);
    return true;
}

bool IsValidWordCount(size_t count)
{
    return count == 12 || count == 15 || count == 18 || count == 21 || count == 24;
}

bool FindWord(const std::string& word, uint16_t& index)
{
    // Use exact sequential lookup rather than lower_bound. This list is small
    // (2048 entries), and the direct comparison avoids platform-specific
    // ordering/comparator differences when validating recovery phrases.
    for (size_t i = 0; i < WORD_COUNT; ++i) {
        if (word == BIP39_ENGLISH_WORDS[i]) {
            index = static_cast<uint16_t>(i);
            return true;
        }
    }
    return false;
}

void HashEntropy(const std::vector<unsigned char>& entropy, unsigned char hash[CSHA256::OUTPUT_SIZE])
{
    CSHA256().Write(entropy.data(), entropy.size()).Finalize(hash);
}

void PBKDF2HmacSha512(const std::string& password, const std::string& salt, std::array<unsigned char, 64>& output)
{
    std::vector<unsigned char, secure_allocator<unsigned char>> block(salt.begin(), salt.end());
    block.insert(block.end(), {0, 0, 0, 1});
    CleanBuffer u;
    CleanBuffer accumulator;
    CHMAC_SHA512(reinterpret_cast<const unsigned char*>(password.data()), password.size())
        .Write(block.data(), block.size()).Finalize(u.value.data());
    accumulator.value = u.value;
    for (unsigned int round = 1; round < PBKDF2_ROUNDS; ++round) {
        CHMAC_SHA512(reinterpret_cast<const unsigned char*>(password.data()), password.size())
            .Write(u.value.data(), u.value.size()).Finalize(u.value.data());
        for (size_t i = 0; i < accumulator.value.size(); ++i) accumulator.value[i] ^= u.value[i];
    }
    output = accumulator.value;
    if (!block.empty()) memory_cleanse(block.data(), block.size());
}

} // namespace

bool BIP39EntropyToMnemonic(const std::vector<unsigned char>& entropy, std::string& mnemonic)
{
    if (entropy.size() != 16 && entropy.size() != 20 && entropy.size() != 24 && entropy.size() != 28 && entropy.size() != 32) return false;

    unsigned char hash[CSHA256::OUTPUT_SIZE];
    HashEntropy(entropy, hash);
    const size_t entropy_bits = entropy.size() * 8;
    const size_t checksum_bits = entropy_bits / 32;
    const size_t total_bits = entropy_bits + checksum_bits;
    std::string result;
    for (size_t offset = 0; offset < total_bits; offset += 11) {
        unsigned int index = 0;
        for (size_t bit = 0; bit < 11; ++bit) {
            const size_t position = offset + bit;
            bool value;
            if (position < entropy_bits) {
                value = (entropy[position / 8] >> (7 - (position % 8))) & 1;
            } else {
                value = (hash[0] >> (7 - (position - entropy_bits))) & 1;
            }
            index = (index << 1) | value;
        }
        if (!result.empty()) result.push_back(' ');
        result += BIP39_ENGLISH_WORDS[index];
    }
    memory_cleanse(hash, sizeof(hash));
    mnemonic = std::move(result);
    return true;
}

bool BIP39MnemonicToEntropy(const std::string& mnemonic, std::vector<unsigned char>& entropy)
{
    CleanString normalized;
    if (!NormalizeNFKD(mnemonic, normalized)) {
        LogPrintf("BIP39: mnemonic NFKD normalization failed\n");
        return false;
    }
    std::istringstream stream(normalized.value);
    std::vector<uint16_t> indices;
    std::string word;
    while (stream >> word) {
        uint16_t index;
        if (!FindWord(word, index)) {
            LogPrintf("BIP39: mnemonic contains an unknown word at position %u\n", static_cast<unsigned int>(indices.size() + 1));
            return false;
        }
        indices.push_back(index);
    }
    if (!IsValidWordCount(indices.size())) {
        LogPrintf("BIP39: invalid mnemonic word count: %u\n", static_cast<unsigned int>(indices.size()));
        return false;
    }

    const size_t total_bits = indices.size() * 11;
    const size_t entropy_bits = total_bits * 32 / 33;
    const size_t checksum_bits = total_bits - entropy_bits;
    std::vector<unsigned char> candidate(entropy_bits / 8, 0);
    for (size_t i = 0; i < total_bits; ++i) {
        const bool value = (indices[i / 11] >> (10 - (i % 11))) & 1;
        if (i < entropy_bits && value) candidate[i / 8] |= static_cast<unsigned char>(1U << (7 - (i % 8)));
    }

    unsigned char hash[CSHA256::OUTPUT_SIZE];
    HashEntropy(candidate, hash);
    for (size_t i = 0; i < checksum_bits; ++i) {
        const bool actual = (indices[(entropy_bits + i) / 11] >> (10 - ((entropy_bits + i) % 11))) & 1;
        const bool expected = (hash[0] >> (7 - i)) & 1;
        if (actual != expected) {
            LogPrintf(
                "BIP39: mnemonic checksum mismatch at bit %u (actual=%u expected=%u hash0=%02x entropy_first=%02x entropy_last=%02x last_word_index=%u)\n",
                static_cast<unsigned int>(i),
                static_cast<unsigned int>(actual),
                static_cast<unsigned int>(expected),
                static_cast<unsigned int>(hash[0]),
                static_cast<unsigned int>(candidate.front()),
                static_cast<unsigned int>(candidate.back()),
                static_cast<unsigned int>(indices.back()));
            memory_cleanse(hash, sizeof(hash));
            memory_cleanse(candidate.data(), candidate.size());
            return false;
        }
    }
    memory_cleanse(hash, sizeof(hash));
    entropy = std::move(candidate);
    return true;
}

bool BIP39MnemonicToSeed(const std::string& mnemonic, const std::string& passphrase, std::array<unsigned char, 64>& seed)
{
    // Require a valid checksum and canonicalise whitespace before PBKDF2.
    std::vector<unsigned char> entropy;
    if (!BIP39MnemonicToEntropy(mnemonic, entropy)) return false;
    if (!entropy.empty()) memory_cleanse(entropy.data(), entropy.size());

    CleanString normalized_mnemonic;
    CleanString normalized_passphrase;
    if (!NormalizeNFKD(mnemonic, normalized_mnemonic) || !NormalizeNFKD(passphrase, normalized_passphrase)) return false;

    std::istringstream words(normalized_mnemonic.value);
    std::string word;
    CleanString canonical_mnemonic;
    while (words >> word) {
        if (!canonical_mnemonic.value.empty()) canonical_mnemonic.value.push_back(' ');
        canonical_mnemonic.value += word;
    }
    CleanString salt;
    salt.value = "mnemonic";
    salt.value += normalized_passphrase.value;
    PBKDF2HmacSha512(canonical_mnemonic.value, salt.value, seed);
    return true;
}
