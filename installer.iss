; Surface — Inno Setup script
; Build with: ISCC.exe installer.iss
; Expects out\Surface.exe from the CI staging step.

#define MyAppName "Surface"
#define MyAppVersion "1.8.14"
#define MyAppPublisher "Surface"
#define MyAppExeName "Surface.exe"

[Setup]
AppId={{A3B8D4E2-6C1F-4B7A-9E2D-5F8C1A7B3D64}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\Surface
DefaultGroupName=Surface
DisableProgramGroupPage=yes
OutputDir=out
OutputBaseFilename=Surface-Setup
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=lowest
UninstallDisplayIcon={app}\{#MyAppExeName}
UsePreviousAppDir=yes
CloseApplications=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional icons:"; Flags: unchecked

[Files]
Source: "out\Surface.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\Surface"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\Surface"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Launch Surface"; Flags: nowait postinstall skipifsilent
