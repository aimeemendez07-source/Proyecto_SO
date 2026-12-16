[Setup]
AppName=Simulador SO
AppVersion=1.0
DefaultDirName={autopf}\Simulador SO
DefaultGroupName=Simulador SO
OutputDir=C:\Users\ASUS\Downloads\Proyecto_SO\Instalador
OutputBaseFilename=Setup_SimuladorSO
PrivilegesRequired=lowest
Compression=lzma
SolidCompression=yes

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "C:\Users\ASUS\Downloads\Proyecto_SO\build\simulador.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Simulador SO"; Filename: "{app}\simulador.exe"
Name: "{autodesktop}\Simulador SO"; Filename: "{app}\simulador.exe"

[Run]
Filename: "{app}\simulador.exe"; Description: "Abrir el simulador"; Flags: nowait postinstall skipifsilent