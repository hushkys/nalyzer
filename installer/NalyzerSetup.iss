#define MyAppName "Nalyzer+ Security Center"
#define MyAppVersion "4.0.0"
#define MyAppPublisher "Nalyzer"
#define MyAppExeName "nalyzer_backend.exe"

[Setup]
AppId={{8D2A1B90-1E33-4F7F-A222-9F4D0E3D2B14}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
OutputDir=..\output
OutputBaseFilename=NalyzerPlus-Installer
SetupIconFile=..\assets\nalyzer.ico

; Oprava roztazenych obrazku
WizardImageFile=..\assets\installer_wizard.bmp
WizardSmallImageFile=..\assets\installer_header.bmp
WizardImageStretch=no
WizardSmallImageBackColor=clWhite

Compression=lzma2/ultra64
SolidCompression=yes
WizardStyle=modern
ArchitecturesInstallIn64BitMode=x64

; Vzdy vyzadovat administrátorska prava
PrivilegesRequired=admin

CloseApplications=yes
CloseApplicationsFilter=*.*

DisableWelcomePage=no
DisableDirPage=no
DisableProgramGroupPage=no

[Types]
Name: "full"; Description: "Hlavni PC (Kompletni ochrana + Server + GUI)"
Name: "agent"; Description: "Agent (Pouze odesilani dat na server)"
Name: "server"; Description: "Centralni Server (Prijem dat a sprava)"
Name: "custom"; Description: "Vlastni instalace"; Flags: iscustom

[Components]
Name: "core"; Description: "Jadro Nalyzer+ (Zabezpecena komunikace)"; Types: full agent server custom; Flags: fixed
Name: "gui"; Description: "Graficke uzivatelske rozhrani (GUI)"; Types: full server custom
Name: "antivirus"; Description: "Antivirovy modul"; Types: full agent custom
Name: "firewall"; Description: "Sprava Firewallu"; Types: full agent custom
Name: "xdr"; Description: "Rozsirena detekce hrozeb (XDR)"; Types: full agent custom

[Languages]
Name: "czech"; MessagesFile: "compiler:Languages\Czech.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Components: gui; Flags: unchecked
Name: "installservice"; Description: "Nainstalovat jako sluzbu na pozadi (Automaticke spusteni)"; GroupDescription: "Sluzby:"

[Files]
Source: "..\backend\build\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\backend\public\*"; DestDir: "{app}\public"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\assets\nalyzer.ico"; DestDir: "{app}\assets"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\assets\nalyzer.ico"; Components: gui
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon; IconFilename: "{app}\assets\nalyzer.ico"; Components: gui

[Run]
; Instalace a spusteni sluzby (pokud uzivatel vybral tuto moznost)
Filename: "{app}\{#MyAppExeName}"; Parameters: "--install"; Description: "Instalace bezpecnostni sluzby..."; StatusMsg: "Instaluji a spoustim sluzbu na pozadi..."; Tasks: installservice; Flags: runhidden waituntilterminated
Filename: "net.exe"; Parameters: "start NalyzerPlusService"; Description: "Spousteni sluzby..."; StatusMsg: "Startuji Nalyzer+ sluzbu..."; Tasks: installservice; Flags: runhidden waituntilterminated

; Spusteni GUI po instalaci (pokud ma GUI a nespousti to rovnou jako service s GUI z jineho mista)
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent runascurrentuser; Components: gui

[UninstallRun]
Filename: "net.exe"; Parameters: "stop NalyzerPlusService"; Flags: runhidden waituntilterminated
Filename: "{app}\{#MyAppExeName}"; Parameters: "--uninstall"; Flags: runhidden waituntilterminated
Filename: "taskkill.exe"; Parameters: "/F /IM nalyzer_backend.exe /T"; Flags: runhidden waituntilterminated skipifdoesntexist

[Code]
procedure CurStepChanged(CurStep: TSetupStep);
var
  ResultCode: Integer;
begin
  if CurStep = ssInstall then
  begin
    // Zastavit službu a aplikaci před tím, než se začnou přepisovat soubory
    Exec('net.exe', 'stop NalyzerPlusService', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
    Exec('taskkill.exe', '/F /IM nalyzer_backend.exe /T', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
    Sleep(1000);
  end;
end;
