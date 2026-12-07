; Securepoint SSL VPN - setup.exe (Inno Setup 6.3 or newer)
;
; Built by .github/workflows/release.yml:
;   ISCC /DAppVersion=<x.y.z> /DAppVersionText=<tag version> /DStageDir=<staged service variant>
;        /DOutputDir=<dir> /DOutputBaseName=<name> [/DUseSignTool /Sspsign=<signtool command>]
;        setup.iss
;
; Same behavior as installer/wix/Product.wxs: per-machine install to Program Files,
; Windows service "Securepoint VPN" (auto start), TAP driver via tapinstall.exe,
; Start menu shortcut, clean uninstall that keeps user data.
; The AppId must never change, otherwise upgrades install side by side.

#if VER < EncodeVer(6, 3, 0)
  #error Inno Setup 6.3 or newer is required
#endif

#ifndef AppVersion
  #define AppVersion "0.0.0"
#endif
#ifndef AppVersionText
  #define AppVersionText AppVersion
#endif
#ifndef StageDir
  #define StageDir "..\..\stage\service"
#endif
#ifndef OutputDir
  #define OutputDir "..\..\dist"
#endif
#ifndef OutputBaseName
  #define OutputBaseName "SecurepointSSLVPN-" + AppVersionText + "-setup"
#endif

#define AppName "Securepoint SSL VPN"
#define AppGuid "F78AEAEE-BD67-4226-96AF-FFAF89512163"
#define ServiceName "Securepoint VPN"

[Setup]
AppId={{{#AppGuid}}
AppName={#AppName}
AppVersion={#AppVersionText}
AppVerName={#AppName} {#AppVersionText}
AppPublisher=Securepoint
VersionInfoVersion={#AppVersion}
VersionInfoProductName={#AppName}
DefaultDirName={autopf}\{#AppName}
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#OutputDir}
OutputBaseFilename={#OutputBaseName}
SetupIconFile=..\..\client\data\images_new\app-icon.ico
UninstallDisplayIcon={app}\SSLVpnClient.exe
LicenseFile=..\..\LICENSE.txt
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
CloseApplications=yes
#ifdef UseSignTool
SignTool=spsign
SignedUninstaller=yes
#endif

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "german"; MessagesFile: "compiler:Languages\German.isl"

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\SSLVpnClient.exe"; WorkingDir: "{app}"

[Run]
; TAP driver on first install only (an upgrade keeps the existing adapter).
Filename: "{app}\bin\tapinstall.exe"; Parameters: "install ""{app}\bin\driver\win10\OemVista.inf"" tap0901"; \
  WorkingDir: "{app}\bin"; StatusMsg: "Installing the TAP network driver..."; \
  Flags: runhidden waituntilterminated; Check: IsFirstInstall
; Register the service (qtservice "-i" is a no-op if it already exists), set it to auto start, start it.
Filename: "{app}\SPSSLVpnService.exe"; Parameters: "-i"; StatusMsg: "Installing the VPN service..."; \
  Flags: runhidden waituntilterminated
Filename: "{sys}\sc.exe"; Parameters: "config ""{#ServiceName}"" start= auto"; Flags: runhidden waituntilterminated
Filename: "{sys}\net.exe"; Parameters: "start ""{#ServiceName}"""; StatusMsg: "Starting the VPN service..."; \
  Flags: runhidden waituntilterminated

[UninstallRun]
Filename: "{sys}\net.exe"; Parameters: "stop ""{#ServiceName}"""; Flags: runhidden waituntilterminated; RunOnceId: "StopService"
Filename: "{app}\SPSSLVpnService.exe"; Parameters: "-u"; Flags: runhidden waituntilterminated; RunOnceId: "RemoveService"
Filename: "{app}\bin\tapinstall.exe"; Parameters: "remove tap0901"; WorkingDir: "{app}\bin"; \
  Flags: runhidden waituntilterminated; RunOnceId: "RemoveTapDriver"

; User data is not touched on uninstall: per-user data lives in %APPDATA%,
; checksums in the HKLM registry (Securepoint\SSLVPN), and files the service
; creates at runtime (service.ini, logs) are not removed (no [UninstallDelete] section on purpose).

[Code]
var
  FirstInstall: Boolean;

function InitializeSetup(): Boolean;
begin
  FirstInstall := not RegKeyExists(HKLM64,
    'Software\Microsoft\Windows\CurrentVersion\Uninstall\{{#AppGuid}}_is1');
  Result := True;
end;

function IsFirstInstall(): Boolean;
begin
  Result := FirstInstall;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  ResultCode: Integer;
begin
  // Stop a running service so its files can be replaced on upgrade.
  Exec(ExpandConstant('{sys}\net.exe'), 'stop "{#ServiceName}"', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
  Result := '';
end;
