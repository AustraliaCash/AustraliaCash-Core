// Copyright (c) 2026 The AustraliaCash developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <boost/test/unit_test.hpp>

#include <bip39.h>
#include <util/strencodings.h>

#include <algorithm>
#include <array>
#include <cstddef>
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

BOOST_AUTO_TEST_CASE(bip39_nfkd_passphrase_equivalence)
{
    const std::string mnemonic = "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about";
    std::array<unsigned char, 64> composed{};
    std::array<unsigned char, 64> decomposed{};
    BOOST_CHECK(BIP39MnemonicToSeed(mnemonic, "\\xc3\\xa9", composed));
    BOOST_CHECK(BIP39MnemonicToSeed(mnemonic, "e\\xcc\\x81", decomposed));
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

BOOST_AUTO_TEST_SUITE_END()
