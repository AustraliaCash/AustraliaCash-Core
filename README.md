# AustraliaCash Core

**The AustraliaCash blockchain — rebuilt, modernised and moving forward.**

AustraliaCash (AUS) is an independent, decentralised peer-to-peer cryptocurrency originally established in 2018.

AustraliaCash Core is the reference full-node software powering the AustraliaCash network. It enables users to participate in the network, validate transactions and blocks, maintain the blockchain, manage wallets and communicate with other nodes.

This release represents a major modernisation of the original AustraliaCash codebase, bringing its historic blockchain implementation forward through an extensively upgraded Bitcoin-derived architecture while preserving the identity, consensus rules and compatibility of the original AUS blockchain.

---

## Project Overview

| Property | Details |
|---|---|
| Project | AustraliaCash |
| Currency | AustraliaCash |
| Ticker | AUS |
| Blockchain | AustraliaCash |
| Established | 2018 |
| Software | AustraliaCash Core |
| Repository | AustraliaCash-Core |
| Release status | Production release |
| Mainnet | **Active** |
| Testnet | Available for testing and development |
| Development | Ongoing |

## Release Overview

AustraliaCash Core has undergone a substantial codebase modernisation, bringing the original project into a modern Bitcoin-derived software architecture.

The upgraded implementation incorporates improvements across the core node, blockchain validation, networking, wallet infrastructure, build system and supporting dependencies.

The objective has been to modernise the underlying technology without losing the original AustraliaCash blockchain identity.

### Key Improvements

- Modernised Bitcoin-derived Core architecture.
- Updated build infrastructure and dependencies.
- Improved blockchain validation and chain management.
- Restored maximum reorganisation length protection.
- Updated networking and node infrastructure.
- Improved wallet and transaction handling.
- Preserved historical AustraliaCash address and key compatibility.
- Maintained original blockchain parameters and consensus requirements.
- Updated testing and continuous integration infrastructure.
- Production-ready mainnet configuration.

## Network Compatibility

Preserving the original AustraliaCash blockchain and historical compatibility has been a central priority throughout the modernisation.

The implementation maintains focus on:

- Original AUS address formats.
- Public and private key encoding.
- Blockchain parameters and consensus rules.
- Genesis block and historical chain data.
- Network identifiers and protocol compatibility.
- Wallet restoration and existing funds.
- Compatibility with the original AustraliaCash network.

The modernised codebase is intended to continue the original AustraliaCash blockchain rather than introduce an unrelated replacement network.

## Mainnet & Testnet

**AustraliaCash Mainnet is active.**

This release supports the production AustraliaCash network and its original blockchain identity.

Mainnet is the primary network for AUS users, miners, node operators and wallet services.

Testnet remains available for development, experimentation, software testing and validation of future updates without affecting the production blockchain.

Users upgrading from earlier AustraliaCash software should always maintain secure wallet backups and verify their installation and blockchain synchronisation before relying on the upgraded software.

## Building

AustraliaCash Core uses the Autotools build system.

On Ubuntu/Debian, install the basic build dependencies:

```bash
sudo apt update
sudo apt install build-essential libtool autotools-dev automake pkg-config \
  python3 git
```

Clone the repository:

```bash
git clone https://github.com/AustraliaCash/AustraliaCash-Core.git
cd AustraliaCash-Core
```

Generate the build configuration:

```bash
./autogen.sh
```

Configure and build:

```bash
./configure
make -j"$(nproc)"
```

For additional platform-specific dependencies and build options, refer to the documentation in `doc/`.

## Running a Node

After building, the node binaries are available in the `src/` directory.

Start the AustraliaCash daemon:

```bash
./src/australiacashd -daemon
```

Check blockchain status:

```bash
./src/australiacash-cli getblockchaininfo
```

Stop the node:

```bash
./src/australiacash-cli stop
```

Network selection and configuration depend on the network parameters compiled into the release.

## Repository Structure

| Directory | Purpose |
|---|---|
| `src/` | Core node and wallet implementation |
| `src/qt/` | Qt graphical wallet |
| `doc/` | Documentation and build instructions |
| `contrib/` | Supporting tools and utilities |
| `share/` | Shared project resources |
| `.github/` | GitHub workflows and CI |

## Security

AustraliaCash Core is cryptocurrency infrastructure software.

Users should maintain secure, independently stored backups of wallet files and private keys.

Always obtain software from the official AustraliaCash repository and verify release information before installation.

Security vulnerabilities should be reported privately so they can be investigated and addressed responsibly.

## Contributing

AustraliaCash remains an actively maintained open-source project.

Contributions, bug reports, testing and code reviews are welcome.

When contributing:

1. Keep changes focused and documented.
2. Preserve historical AustraliaCash compatibility.
3. Test changes before submitting pull requests.
4. Ensure builds and applicable CI checks pass.
5. Clearly identify changes affecting consensus, wallet compatibility or network behaviour.

Contributions should be submitted through GitHub pull requests.

## Project History

AustraliaCash began in 2018 as an independent cryptocurrency project.

This release marks a significant milestone in its continued development: the original AustraliaCash codebase has been brought forward into a modern Core architecture while retaining its established blockchain identity.

The work represents a commitment to continuity, compatibility and long-term maintainability.

The objective remains straightforward:

**Preserve AustraliaCash. Modernise its technology. Strengthen its foundations for the future.**

---

**AustraliaCash — AUS**

*An independent cryptocurrency project. Continuing since 2018.*
