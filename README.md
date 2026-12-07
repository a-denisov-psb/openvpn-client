# Securepoint SSL VPN Client (v2)

The Securepoint SSL VPN Client is a Windows GUI wrapper around OpenVPN, written in C++ with Qt 5. It manages VPN profiles and uses a Windows service to establish connections without requiring administrator permissions. The current version is 2.0.50 (see `client/src/main.cpp`).

## Origin

This repository is a fork of [Securepoint/openvpn-client](https://github.com/Securepoint/openvpn-client), originally developed by Securepoint GmbH.

## Scope

Only the v2 client is maintained in this repository.

## Build

- Requires Qt 5 and a Windows build environment with Visual Studio (MSVC).
- The code is split into three qmake projects:
  - `client/` – the GUI client (`SSLVpnClient`)
  - `service/` – the Windows service (`SPSSLVpnService`)
  - `checksum/` – the helper tool `checksum`
- The client is built either as the service variant or as the portable variant. Switch between them with the `DEFINES` lines in `client/SSLVpnClient.pro`.

See [.build.txt](.build.txt) for details.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

## License

Licensed under the GNU General Public License v2. See [LICENSE.txt](LICENSE.txt).
