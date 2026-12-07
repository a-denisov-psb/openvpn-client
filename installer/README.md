# Release build

The workflow [`.github/workflows/release.yml`](../.github/workflows/release.yml) builds the Windows release artifacts and attaches them to a GitHub release:

| File | Content |
|------|---------|
| `SecurepointSSLVPN-<version>-portable.zip` | Portable client (`_PORTABLE` build), `bin/x32` and `bin/x64` |
| `SecurepointSSLVPN-<version>-installer.msi` | MSI package (WiX Toolset), defined in [`wix/Product.wxs`](wix/Product.wxs) |
| `SecurepointSSLVPN-<version>-setup.exe` | Setup wizard (Inno Setup), defined in [`inno/setup.iss`](inno/setup.iss) |
| `SecurepointSSLVPN-<version>-SHA256SUMS.txt` | SHA256 checksums of the files above |

`<version>` is the release tag without a leading `v` (`v2.1.0` → `2.1.0`). MSI, setup and the executables' version info use the numeric part only (`2.1.0-rc1` → `2.1.0`).

## Triggers

- **Release published** (`release: published`): builds the tagged commit and uploads the files to that release (`gh release upload --clobber`).
- **Manual dry run** (`workflow_dispatch`): builds the selected ref, uses the `tag` input only as version label and uploads the files as a workflow artifact. Nothing is attached to a release.

## Required secrets

Create these as repository secrets (*Settings → Secrets and variables → Actions*):

| Secret | Content |
|--------|---------|
| `SIGNING_CERT_PFX` | Code signing certificate with private key, PFX file encoded as base64 |
| `SIGNING_CERT_PASSWORD` | Password of the PFX file |

The workflow fails in its first steps if one of them is missing.

Encode the PFX on Windows:

```powershell
[Convert]::ToBase64String([IO.File]::ReadAllBytes("codesign.pfx")) | Set-Clipboard
```

or on Linux/macOS:

```bash
base64 -w0 codesign.pfx
```

Client and service **must** be signed with the same certificate: the service only accepts clients whose Authenticode signer certificate equals its own (see `clientUsesSameCodeSigningCertificate` in `service/sslserver.cpp`). The workflow signs `SSLVpnClient.exe` (both variants), `SPSSLVpnService.exe` and `checksum.exe` before packaging, then the MSI, `setup.exe` and the Inno Setup uninstaller. The certificate is imported into the runner's user store, used by thumbprint and removed at the end of the job; the PFX file is deleted right after the import.

## Pinned versions

All versions and hashes are set in the `env:` block at the top of the workflow.

| Variable | Value | Used for |
|----------|-------|----------|
| `QT_VERSION` / `QT_ARCH` | 5.15.2 / `win32_msvc2019` | Qt (installed with aqtinstall) |
| `MSVC_PREFERRED_TOOLSET` | 14.29 (VS 2019) | MSVC toolset, falls back to the runner default if missing |
| `OPENVPN_VERSION` / `OPENVPN_BUILD` | 2.6.23 / I002 | `openvpn.exe` and DLLs from the official MSI (x86 and amd64) |
| `TAP_WINDOWS_VERSION` | 9.27.0 | tap0901 driver and `devcon.exe` (shipped as `tapinstall.exe`) |
| `QT_OPENSSL_VERSION` | 1.1.1w | OpenSSL runtime for Qt's `QSslSocket` (FireDaemon build, x86) |
| `WIX_VERSION` | 5.0.2 | WiX Toolset (`dotnet tool`) and `WixToolset.Util.wixext` |
| `INNO_SETUP_VERSION` | 6.7.0 | Inno Setup, only installed if the runner image has none |

Actions are pinned to major tags (`actions/checkout@v5`, `actions/upload-artifact@v5`, `ilammy/msvc-dev-cmd@v1`). `jurplel/install-qt-action` publishes no major tag and is pinned to `v4.5.0`.

### Bumping a third-party binary

1. Download the new file from the same source:
   - OpenVPN: `https://build.openvpn.net/downloads/releases/OpenVPN-<version>-<build>-amd64.msi` and `-x86.msi`
   - tap-windows6: `https://github.com/OpenVPN/tap-windows6/releases/download/<version>/dist.win10.zip`
   - OpenSSL 1.1: `https://download.firedaemon.com/FireDaemon-OpenSSL/openssl-<version>.zip`
2. Verify the download (e.g. the OpenVPN `.asc` signature) and compute its hash:

   ```bash
   sha256sum OpenVPN-2.6.24-I001-amd64.msi
   ```

3. Update the version and `*_SHA256` variables in the workflow. A wrong hash fails the build.
4. Run a dry run (below) before publishing a release.

## Package layout

Service variant (MSI and `setup.exe`, installed to `C:\Program Files\Securepoint SSL VPN`):

```
SSLVpnClient.exe  SPSSLVpnService.exe  checksum.exe  Qt/OpenSSL/C++ runtime
bin\openvpn.exe + DLLs   bin\tapinstall.exe
bin\driver\OemVista.inf  bin\driver\win10\OemVista.inf  (+ tap0901.sys/.cat)
```

Portable variant (zip): the same, but OpenVPN and the TAP tools are in `bin\x32\` and `bin\x64\`.

Both installers are x64 only and ship the 64-bit OpenVPN and `tapinstall.exe` (the Qt executables are 32-bit). They register the service `Securepoint VPN` (auto start), install the tap0901 driver on first install, and create a Start menu shortcut. Uninstall stops and removes the service and the driver. User data (`%APPDATA%`, registry checksums, runtime files such as `service.ini` and logs) is kept.

## Dry run

1. *Actions → Release → Run workflow*.
2. Pick the branch to build (e.g. `develop`) and enter a version label, e.g. `v2.1.0`.
3. Download the artifact `SecurepointSSLVPN-<version>` from the run summary.

The signing secrets are needed for dry runs as well.

## Local builds

The installer definitions can be built outside CI from a staged directory:

```powershell
wix build installer\wix\Product.wxs -arch x64 -ext WixToolset.Util.wixext -d Version=2.1.0 -d StageDir=C:\stage\service -o dist\SecurepointSSLVPN-2.1.0-installer.msi
```

```powershell
& "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe" /DAppVersion=2.1.0 /DStageDir=C:\stage\service /DOutputDir=C:\dist installer\inno\setup.iss
```

The installer identity must stay stable: `UpgradeCode` in `Product.wxs` and `AppGuid` in `setup.iss` must never change.
