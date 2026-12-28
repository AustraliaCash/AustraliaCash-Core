// Copyright (c) 2026 The AustraliaCash developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <boost/test/unit_test.hpp>

#include <bip39.h>
#include <crypto/sha256.h>
#include <random.h>
#include <util/strencodings.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

BOOST_AUTO_TEST_SUITE(bip39_tests)

BOOST_AUTO_TEST_CASE(bip39_english_zero_entropy_vector)
{
    const std::vector<unsigned char> entropy(16, 0);
    const std::string expected = "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about";
    std::string mnemonic;
    BOOST_CHECK(BIP39EntropyToMnemonic(entropy, mnemonic));
    BOOST_CHECK_EQUAL(mnemonic, expected);

    std::vector<unsigned char> decoded;
    BOOST_CHECK(BIP39MnemonicToEntropy(mnemonic, decoded));
    BOOST_CHECK_EQUAL(HexStr(decoded), HexStr(entropy));

    std::array<unsigned char, 64> seed{};
    BOOST_CHECK(BIP39MnemonicToSeed(mnemonic, "TREZOR", seed));
    BOOST_CHECK_EQUAL(HexStr(seed), "c55257c360c07c72029aebc1b53c05ed0362ada38ead3e3e9efa3708e53495531f09a6987599d18264c1e1c92f2cf141630c7a3c4ab7c81b2f001698e7463b04");
}


BOOST_AUTO_TEST_CASE(bip39_nonzero_entropy_sha256_vector)
{
    // Independently verified with the standard SHA256 implementation:
    // SHA256(f416208e8f1d85cb1adfb5218ec14022) =
    // ee ff 86 a0 d8 96 9f 8f 12 40 0b c9 7b 36 98 95
    // 98 d2 e5 63 9a ba b6 d5 39 8a 8f 27 5f ca 9c 29
    const std::vector<unsigned char> entropy{
        0xf4, 0x16, 0x20, 0x8e, 0x8f, 0x1d, 0x85, 0xcb,
        0x1a, 0xdf, 0xb5, 0x21, 0x8e, 0xc1, 0x40, 0x22
    };
    unsigned char hash[CSHA256::OUTPUT_SIZE];
    CSHA256().Write(entropy.data(), entropy.size()).Finalize(hash);
    BOOST_CHECK_EQUAL(HexStr(hash), "eeff86a0d8969f8f12400bc97b36989598d2e5639abab6d5398a8f275fca9c29");
}

BOOST_AUTO_TEST_CASE(bip39_nonzero_entropy_roundtrip)
{
    // Regression vector captured from the Windows failure: it is a valid
    // BIP39 phrase and must decode to the original 128-bit entropy.
    const std::vector<unsigned char> entropy{
        0xf4, 0x16, 0x20, 0x8e, 0x8f, 0x1d, 0x85, 0xcb,
        0x1a, 0xdf, 0xb5, 0x21, 0x8e, 0xc1, 0x40, 0x22
    };
    const std::string expected = "village rain casual bullet success tortoise hidden wall canoe invite exotic easy";

    std::string mnemonic;
    BOOST_REQUIRE(BIP39EntropyToMnemonic(entropy, mnemonic));
    BOOST_CHECK_EQUAL(mnemonic, expected);

    std::vector<unsigned char> decoded;
    BOOST_REQUIRE(BIP39MnemonicToEntropy(expected, decoded));
    BOOST_CHECK_EQUAL(HexStr(decoded), HexStr(entropy));
}

BOOST_AUTO_TEST_CASE(bip39_nfkd_passphrase_equivalence)
{
    const std::string mnemonic = "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about";
    std::array<unsigned char, 64> composed{};
    std::array<unsigned char, 64> decomposed{};
    BOOST_CHECK(BIP39MnemonicToSeed(mnemonic, "\xc3\xa9", composed));
    BOOST_CHECK(BIP39MnemonicToSeed(mnemonic, "e\xcc\x81", decomposed));
    BOOST_CHECK(composed == decomposed);
}

BOOST_AUTO_TEST_CASE(bip39_rejects_invalid_checksum_and_word)
{
    std::vector<unsigned char> entropy;
    BOOST_CHECK(!BIP39MnemonicToEntropy("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon", entropy));
    BOOST_CHECK(!BIP39MnemonicToEntropy("notaword abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", entropy));
}

BOOST_AUTO_TEST_CASE(bip39_supports_24_word_mnemonics)
{
    const std::vector<unsigned char> entropy(32, 0);
    std::string mnemonic;
    BOOST_CHECK(BIP39EntropyToMnemonic(entropy, mnemonic));
    BOOST_CHECK_EQUAL(std::count(mnemonic.begin(), mnemonic.end(), ' ') + 1, 24);
    std::vector<unsigned char> decoded;
    BOOST_CHECK(BIP39MnemonicToEntropy(mnemonic, decoded));
    BOOST_CHECK_EQUAL(HexStr(decoded), HexStr(entropy));
}


BOOST_AUTO_TEST_CASE(bip39_empty_passphrase_vector)
{
    const std::string mnemonic = "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about";
    std::array<unsigned char, 64> seed{};
    BOOST_REQUIRE(BIP39MnemonicToSeed(mnemonic, "", seed));
    BOOST_CHECK_EQUAL(HexStr(seed), "5eb00bbddcf069084889a8ab9155568165f5c453ccb85e70811aaed6f6da5fc19a5ac40b389cd370d086206dec8aa6c43daea6690f20ad3d8d48b2d2ce9e38e4");
}

BOOST_AUTO_TEST_CASE(bip39_random_entropy_roundtrip)
{
    // Deterministic pseudo-random inputs make this repeatable in CI.
    uint64_t state = 0x9e3779b97f4a7c15ULL;
    for (int test = 0; test < 10000; ++test) {
        std::vector<unsigned char> entropy(16);
        for (auto& byte : entropy) {
            state ^= state >> 12;
            state ^= state << 25;
            state ^= state >> 27;
            byte = static_cast<unsigned char>((state * 0x2545F4914F6CDD1DULL) >> 56);
        }

        std::string mnemonic;
        BOOST_REQUIRE_MESSAGE(BIP39EntropyToMnemonic(entropy, mnemonic), "failed to encode entropy at iteration " << test);

        std::vector<unsigned char> decoded;
        BOOST_REQUIRE_MESSAGE(BIP39MnemonicToEntropy(mnemonic, decoded), "generated mnemonic failed checksum validation at iteration " << test << ": " << mnemonic);
        BOOST_CHECK_MESSAGE(decoded == entropy, "entropy roundtrip mismatch at iteration " << test);

        std::array<unsigned char, 64> seed{};
        BOOST_REQUIRE_MESSAGE(BIP39MnemonicToSeed(mnemonic, "", seed), "seed derivation failed at iteration " << test << ": " << mnemonic);
    }
}


BOOST_AUTO_TEST_CASE(bip39_strong_random_entropy_roundtrip)
{
    // Exercise the same operating-system-backed RNG used by createwallet.
    // A generated mnemonic must always decode to the exact entropy supplied.
    for (int test = 0; test < 10000; ++test) {
        std::array<unsigned char, 16> random_entropy{};
        GetStrongRandBytes(random_entropy);
        const std::vector<unsigned char> entropy(random_entropy.begin(), random_entropy.end());

        std::string mnemonic;
        BOOST_REQUIRE_MESSAGE(BIP39EntropyToMnemonic(entropy, mnemonic), "failed to encode strong random entropy at iteration " << test);

        std::vector<unsigned char> decoded;
        BOOST_REQUIRE_MESSAGE(BIP39MnemonicToEntropy(mnemonic, decoded), "strong random mnemonic failed checksum validation at iteration " << test);
        BOOST_CHECK_MESSAGE(std::equal(decoded.begin(), decoded.end(), entropy.begin(), entropy.end()), "strong random entropy roundtrip mismatch at iteration " << test);
    }
}

BOOST_AUTO_TEST_SUITE_END()
