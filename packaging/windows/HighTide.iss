[Setup]
AppId=HighTide.HudsonRiverTideSimulation
AppName=High Tide
AppVersion={#ReleaseVersion}
DefaultDirName={localappdata}\Programs\High Tide
PrivilegesRequired=lowest
ArchitecturesAllowed=x64
DisableProgramGroupPage=yes
CloseApplications=yes
RestartApplications=no
UninstallDisplayIcon={app}\HudRiverTideSim.exe
OutputBaseFilename=HighTide-Setup
Compression=lzma2
SolidCompression=yes

[Files]
Source: "{#Payload}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{userprograms}\High Tide"; Filename: "{sys}\WindowsPowerShell\v1.0\powershell.exe"; Parameters: "-NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -File ""{app}\Launch-HighTide.ps1"""; WorkingDir: "{app}"; IconFilename: "{app}\HudRiverTideSim.exe"

[Run]
Filename: "{sys}\WindowsPowerShell\v1.0\powershell.exe"; Parameters: "-NoProfile -WindowStyle Hidden -ExecutionPolicy Bypass -File ""{app}\Launch-HighTide.ps1"""; WorkingDir: "{app}"; Description: "Launch High Tide"; Flags: nowait postinstall skipifsilent runhidden
