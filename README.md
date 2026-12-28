# AustraliaCash Core

**The AustraliaCash blockchain — rebuilt, modernised and moving forward.**

AustraliaCash (AUS) is a decentralised, peer-to-peer cryptocurrency originally developed in 2018. AustraliaCash Core is the reference full-node software used to participate in the AustraliaCash network, validate transactions, maintain the blockchain and communicate with other nodes.

This repository continues the original AustraliaCash project, bringing its historic codebase forward through an extensive upgrade to a modern Bitcoin-derived architecture while working to preserve the identity and compatibility of the original AUS blockchain.

---

## Project Overview

| Property | Details |
|---|---|
| Project | AustraliaCash |
| Currency | AustraliaCash |
| Ticker | AUS |
| Blockchain | AustraliaCash |
| Original project | 2018 |
| Software | AustraliaCash Core |
| Repository | AustraliaCash-Core |
| Development status | Active development |
| Primary network | Testnet |
| Mainnet | Compatibility retained for controlled testing |

## Development

AustraliaCash Core is undergoing a significant codebase modernisation.

The upgrade brings the original AustraliaCash implementation forward using a newer Bitcoin-derived codebase, incorporating improvements to the underlying node architecture, build system, networking, wallet infrastructure and blockchain functionality.

Development priorities include:

- Preserving original AustraliaCash blockchain compatibility.
- Maintaining historical address and key compatibility.
- Modernising the underlying Core implementation.
- Updating build infrastructure and dependencies.
- Improving wallet and node functionality.
- Maintaining compatibility with existing blockchain data where applicable.
- Expanding testing, validation and network infrastructure.

## Network Compatibility

AustraliaCash development prioritises preserving the original blockchain identity and historical compatibility.

Particular attention is being given to:

- Original AUS address formats.
- Public and private key encoding.
- Blockchain parameters and consensus rules.
- Genesis block and historical chain data.
- Network identifiers and protocol compatibility.
- Wallet restoration and existing funds.

**Important:** A modernised codebase does not automatically guarantee compatibility with every historical wallet or blockchain feature. Compatibility must be verified through testing.

## Testnet & Mainnet

The current development focus is the AustraliaCash test network.

The software is also being maintained with mainnet compatibility for controlled testing and validation against the original AustraliaCash blockchain.

Testnet is the recommended environment for development, experimentation, wallet testing and node validation.

Mainnet users should exercise caution and verify wallet backups and blockchain compatibility before deploying upgraded software.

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

Start the daemon:

```bash
./src/australiacashd -daemon
```

Access the command-line interface:

```bash
./src/australiacash-cli getblockchaininfo
```

Stop the node:

```bash
./src/australiacash-cli stop
```

Actual network selection and configuration depend on the network parameters compiled into the release.

## Repository Structure

The repository contains the AustraliaCash Core source code, build infrastructure, wallet components, networking implementation, testing infrastructure and supporting documentation.

Important directories include:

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

Always maintain secure backups of wallet data and private keys.

Do not use experimental builds to manage significant funds without independently verifying their compatibility and stability.

Report suspected security vulnerabilities privately rather than publishing exploitable details.

## Contributing

Development contributions, bug reports, testing and code reviews are welcome.

When contributing:

1. Keep changes focused and documented.
2. Preserve historical AustraliaCash compatibility wherever possible.
3. Test changes before submitting pull requests.
4. Ensure builds and applicable CI checks pass.
5. Clearly identify any changes affecting consensus, wallet compatibility or network behaviour.

Please submit changes through GitHub pull requests.

## Project History

AustraliaCash began in 2018 as an independent cryptocurrency project.

This repository represents the continued development of that original project, with the goal of preserving its identity while bringing its underlying software infrastructure into a modern, maintainable state.

The objective is straightforward: **preserve AustraliaCash, modernise its technology and build a solid foundation for its future.**

---

**AustraliaCash — AUS**

*An independent cryptocurrency project. Continuing since 2018.*
