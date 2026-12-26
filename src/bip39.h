// Copyright (c) 2026 The AustraliaCash developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.
#ifndef BITCOIN_BIP39_H
#define BITCOIN_BIP39_H

#include <array>
#include <string>
#include <vector>

/** Encode 128, 160, 192, 224, or 256 bits of entropy as a BIP39 English mnemonic. */
bool BIP39EntropyToMnemonic(const std::vector<unsigned char>& entropy, std::string& mnemonic);

/** Validate a BIP39 English mnemonic and return its entropy. */
bool BIP39MnemonicToEntropy(const std::string& mnemonic, std::vector<unsigned char>& entropy);

/** Derive the BIP39 512-bit seed (PBKDF2-HMAC-SHA512, 2048 rounds). */
bool BIP39MnemonicToSeed(const std::string& mnemonic, const std::string& passphrase, std::array<unsigned char, 64>& seed);

#endif // BITCOIN_BIP39_H
