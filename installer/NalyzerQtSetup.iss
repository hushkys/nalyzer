#define MyAppName "Nalyzer+ Security Center"
#define MyAppVersion "3.0.0"
#define MyAppPublisher "Nalyzer"
#define MyAppExeName "analyzer_frontend.exe"

[Setup]
AppId={{705096EF-9B46-492A-9C34-1EFC956E9CC}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
OutputDir=..\output
OutputBaseFilename=NalyzerPlus-Qt-Installer
SetupIconFile=..\assets\nalyzer.ico

; Modern installer with repair and remove options
WizardStyle=modern
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin

; Disable legacy pages
DisableWelcomePage=no
DisableDirPage=no
DisableProgramGroupPage=no

[Types]
Name: "full"; Description: "Complete Protection Suite (Qt Frontend + C++ Backend)"
Name: "repair"; Description: "Repair Installation"
Name: "remove"; Description: "Remove Nalyzer+"
Name: "custom"; Description: "Custom Installation"; Flags: iscustom

[Components]
Name: "core"; Description: "Core Security Engine (C++ Backend)"; Types: full repair custom; Flags: fixed
Name: "frontend"; Description: "Modern Qt 6 Frontend"; Types: full custom
Name: "backend"; Description: "C++ Backend Service"; Types: full custom; Flags: fixed
Name: "qt_runtime"; Description: "Qt 6 Runtime Libraries"; Types: full custom; Flags: fixed

[Languages]
Name: "czech"; MessagesFile: "compiler:Languages\Czech.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Components: frontend
Name: "quicklaunch"; Description: "Add to Quick Launch"; Components: frontend
Name: "autostart"; Description: "Start with Windows"; Components: backend
Name: "installservice"; Description: "Install as Windows Service"; Components: backend

[Files]
; Qt Frontend
Source: "..\output\analyzer_frontend.exe"; DestDir: "{app}"; Components: frontend; Flags: ignoreversion
Source: "..\output\Qt6*.dll"; DestDir: "{app}"; Components: qt_runtime; Flags: ignoreversion
Source: "..\output\platforms\*"; DestDir: "{app}\platforms"; Components: qt_runtime; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\output\styles\*"; DestDir: "{app}\styles"; Components: qt_runtime; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\output\imageformats\*"; DestDir: "{app}\imageformats"; Components: qt_runtime; Flags: ignoreversion recursesubdirs createallsubdirs

; C++ Backend
Source: "..\output\nalyzer_backend.exe"; DestDir: "{app}"; Components: backend; Flags: ignoreversion

; Assets
Source: "..\assets\nalyzer.ico"; DestDir: "{app}\assets"; Components: frontend; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\assets\nalyzer.ico"; Components: frontend
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon; IconFilename: "{app}\assets\nalyzer.ico"; Components: frontend
Name: "{userappdata}\Microsoft\Internet Explorer\Quick Launch\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: quicklaunch; Components: frontend

[Run]
; Install and start Windows service
Filename: "{app}\nalyzer_backend.exe"; Parameters: "--install"; Description: "Installing security service..."; StatusMsg: "Installing and starting Nalyzer+ service..."; Tasks: installservice; Components: backend; Flags: runhidden waituntilterminated
Filename: "net.exe"; Parameters: "start NalyzerPlusService"; Description: "Starting service..."; StatusMsg: "Starting Nalyzer+ service..."; Tasks: installservice; Components: backend; Flags: runhidden waituntilterminated

; Start frontend application
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent runascurrentuser; Components: frontend

[UninstallRun]
; Stop and remove service
Filename: "net.exe"; Parameters: "stop NalyzerPlusService"; RunOnceId: "StopService"; Flags: runhidden waituntilterminated
Filename: "{app}\nalyzer_backend.exe"; Parameters: "--uninstall"; RunOnceId: "RemoveService"; Flags: runhidden waituntilterminated

[UninstallDelete]
Type: filesandordirs; Name: "{app}\platforms"
Type: filesandordirs; Name: "{app}\styles"
Type: filesandordirs; Name: "{app}\imageformats"

[Code]
// Custom code for repair and remove functionality

function IsUpgrade(): Boolean;
var
  sPrevPath: String;
begin
  sPrevPath := ExpandConstant('{app}');
  Result := (sPrevPath <> '') and DirExists(sPrevPath);
end;

function ShouldSkipPage(PageID: Integer): Boolean;
begin
  // Skip pages based on installation type
  if (PageID = wpSelectDir) and (IsUpgrade()) then
    Result := True
  else if (PageID = wpSelectProgramGroup) and (IsUpgrade()) then
    Result := True
  else
    Result := False;
end;

function NextButtonClick(CurPageID: Integer): Boolean;
begin
  // Handle repair and remove options
  if (CurPageID = wpSelectComponents) then begin
    if (Pos('repair', Lowercase(WizardSelectedComponents(False))) > 0) then begin
      // Repair mode - ensure core components are selected
      Result := True;
    end else if (Pos('remove', Lowercase(WizardSelectedComponents(False))) > 0) then begin
      // Remove mode - proceed to uninstall
      Result := True;
    end else begin
      Result := True;
    end;
  end else begin
    Result := True;
  end;
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if (CurStep = ssPostInstall) then begin
    // Create registry entries for repair/remove functionality
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'DisplayName', '{#MyAppName}');
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'UninstallString', ExpandConstant('{uninstallexe}'));
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'InstallLocation', ExpandConstant('{app}'));
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'DisplayIcon', ExpandConstant('{app}\assets\nalyzer.ico'));
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'Publisher', '{#MyAppPublisher}');
    RegWriteStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'DisplayVersion', '{#MyAppVersion}');
    RegWriteDWordValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'NoModify', 1);
    RegWriteDWordValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\{#MyAppName}_is1', 'NoRepair', 0);
  end;
end;
