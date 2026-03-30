[Setup]
AppName=Nalyzer+ Security Center
AppVersion=3.0.0
AppVerName=Nalyzer+ Security Center v3.0.0
AppPublisher=Nalyzer+ Team
DefaultDirName={autopf}\Nalyzer+
DefaultGroupName=Nalyzer+
AllowNoIcons=yes
OutputDir=Output
OutputBaseFilename=NalyzerPlus-Installer
Compression=lzma2/ultra64
SolidCompression=yes
DirExistsWarning=no
UninstallDisplayIcon={app}\analyzer_frontend.exe
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64os
CloseApplications=yes
CloseApplicationsFilter=analyzer_frontend.exe,nalyzer_backend.exe
RestartApplications=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[InstallDelete]
; Smazat stary qml/ adresar - QML je ted embedovany v binarce pres QRC
Type: filesandordirs; Name: "{app}\qml"

[Files]
; Hlavni spustitelne soubory
Source: "..\backend\build\nalyzer_backend.exe"; DestDir: "{app}"; Flags: ignoreversion

; React frontend (serviran backendem pres HTTP na portu 8080)
Source: "..\backend\build\public\*"; DestDir: "{app}\public"; Flags: ignoreversion recursesubdirs skipifsourcedoesntexist

; Qt frontend (legacy - ponechat pro zpetnou kompatibilitu)
Source: "..\frontend\build\analyzer_frontend.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

; Qt DLL knihovny
Source: "..\frontend\build\*.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist

; Qt pluginy
Source: "..\frontend\build\platforms\*";          DestDir: "{app}\platforms";          Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\imageformats\*";       DestDir: "{app}\imageformats";       Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\iconengines\*";        DestDir: "{app}\iconengines";        Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\generic\*";            DestDir: "{app}\generic";            Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\networkinformation\*"; DestDir: "{app}\networkinformation"; Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\tls\*";               DestDir: "{app}\tls";               Flags: ignoreversion recursesubdirs skipifsourcedoesntexist
Source: "..\frontend\build\qmltooling\*";        DestDir: "{app}\qmltooling";        Flags: ignoreversion recursesubdirs skipifsourcedoesntexist

[Icons]
Name: "{group}\Nalyzer+ Security Center"; Filename: "{app}\analyzer_frontend.exe"
Name: "{group}\Uninstall Nalyzer+";       Filename: "{uninstallexe}"
Name: "{commondesktop}\Nalyzer+ Security Center"; Filename: "{app}\analyzer_frontend.exe"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Vytvorit ikonu na plose"; GroupDescription: "Dalsi ikony:"

[Run]
Filename: "{app}\nalyzer_backend.exe"; Description: "Spustit Nalyzer+ Security Center"; Flags: nowait postinstall skipifsilent
Filename: "http://localhost:8080"; Description: "Otevrit v prohlizeci"; Flags: shellexec runasoriginaluser postinstall skipifsilent

[Registry]
Root: HKLM; Subkey: "SOFTWARE\Nalyzer+"; ValueType: string; ValueName: "InstallPath"; ValueData: "{app}";  Flags: uninsdeletekey
Root: HKLM; Subkey: "SOFTWARE\Nalyzer+"; ValueType: string; ValueName: "Version";     ValueData: "3.0.0"; Flags: uninsdeletekeyifempty

[UninstallDelete]
Type: filesandordirs; Name: "{app}\qml"
Type: dirifempty;     Name: "{app}"
