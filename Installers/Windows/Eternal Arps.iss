[Setup]
#define MyApp "Eternal Arps"
//#define PluginScanner "Eternal Arps - Plugin Scanner"
#define CompanyName = "Pitch Innovations"
#define RoamingPath = "{commonappdata}\Pitch Innovations\Eternal Arps"

#define Plugin_BuildDir =  "..\..\Builds\VisualStudio2022\x64\Release"
#define MFX_BuildDir =  "..\..\MFX\Builds\VisualStudio2022\x64\Release"
#define MFX_AAX_BuildDir =  "..\..\MFX\Builds\VisualStudio2022_AAX_ONLY\x64\Release"
#define PluginScanner_BuildDir =  "..\..\Plugin Scanner\Builds\VisualStudio2022\x64\Release"
#define BMIDIInstallerDir = "..\..\Submodules\PI-Toolbox\BMIDI2_SDK\installer"
#define BMIDIInstallerName = "BMIDI_Driver_2.1.0.44.exe"

#define FactoryDir = "{app}\Factory"


AppVersion=1.0.3
VersionInfoVersion=1.0.3

AppName={#MyApp}
VersionInfoProductName = {#MyApp}
AppCopyright=Copyright (C) Pitch Innovations, LLC.
AppPublisher=Pitch Innovations, LLC.
AppPublisherURL=https://www.pitchinnovations.com/
WizardStyle=modern
ArchitecturesInstallIn64BitMode=x64
DefaultDirName={commonpf}\{#CompanyName}\{#MyApp}
DefaultGroupName={#CompanyName}
OutputBaseFilename="{#MyApp} Setup"
SetupLogging=yes
UninstallDisplayIcon={app}\{#MyApp}.exe
InfoBeforeFile=information.txt
SetupIconFile=icon.ico
SolidCompression = yes
Compression = lzma2/max
LZMAUseSeparateProcess=yes
LZMADictionarySize=8192

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "armenian"; MessagesFile: "compiler:Languages\Armenian.isl"
Name: "brazilianportuguese"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"
Name: "bulgarian"; MessagesFile: "compiler:Languages\Bulgarian.isl"
Name: "catalan"; MessagesFile: "compiler:Languages\Catalan.isl"
Name: "corsican"; MessagesFile: "compiler:Languages\Corsican.isl"
Name: "czech"; MessagesFile: "compiler:Languages\Czech.isl"
Name: "danish"; MessagesFile: "compiler:Languages\Danish.isl"
Name: "dutch"; MessagesFile: "compiler:Languages\Dutch.isl"
Name: "finnish"; MessagesFile: "compiler:Languages\Finnish.isl"
Name: "french"; MessagesFile: "compiler:Languages\French.isl"
Name: "german"; MessagesFile: "compiler:Languages\German.isl"
Name: "hebrew"; MessagesFile: "compiler:Languages\Hebrew.isl"
Name: "hungarian"; MessagesFile: "compiler:Languages\Hungarian.isl"
Name: "icelandic"; MessagesFile: "compiler:Languages\Icelandic.isl"
Name: "italian"; MessagesFile: "compiler:Languages\Italian.isl"
Name: "japanese"; MessagesFile: "compiler:Languages\Japanese.isl"
Name: "korean"; MessagesFile: "compiler:Languages\Korean.isl"
Name: "norwegian"; MessagesFile: "compiler:Languages\Norwegian.isl"
Name: "polish"; MessagesFile: "compiler:Languages\Polish.isl"
Name: "portuguese"; MessagesFile: "compiler:Languages\Portuguese.isl"
Name: "russian"; MessagesFile: "compiler:Languages\Russian.isl"
Name: "slovak"; MessagesFile: "compiler:Languages\Slovak.isl"
Name: "slovenian"; MessagesFile: "compiler:Languages\Slovenian.isl"
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "turkish"; MessagesFile: "compiler:Languages\Turkish.isl"
Name: "ukrainian"; MessagesFile: "compiler:Languages\Ukrainian.isl"

[Dirs]
Name: "{commonappdata}\Pitch Innovations\"; Permissions: everyone-full

[Components]
Name: "mfx_vst2_64"; Description: "MIDI FX | VST2 Plugin (.dll)"; Types: full custom; Check: Is64BitInstallMode;
Name: "mfx_vst3_64"; Description: "MIDI FX | VST3 Plugin (.vst3) - Cubase only"; Types: full custom; Check: Is64BitInstallMode;
Name: "mfx_aax_64"; Description: "MIDI FX | AAX Plugin (.aaxplugin)"; Types: full custom; Check: Is64BitInstallMode;
Name: "plugin_vst2_64"; Description: "Instrument | VST2 Plugin (.dll)"; Types: full custom; Check: Is64BitInstallMode;
Name: "plugin_vst3_64"; Description: "Instrument | VST3 Plugin (.vst3)"; Types: full custom; Check: Is64BitInstallMode;
Name: "plugin_aax_64"; Description: "Instrument | AAX Plugin (.aaxplugin)"; Types: full custom; Check: Is64BitInstallMode;
Name: "plugin_standalone_64"; Description: "Instrument | Standalone App (.exe) with BMIDI Virtual Driver"; Types: full custom; Check: Is64BitInstallMode;

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}";

[Files]
Source: "{#Plugin_BuildDir}\VST\{#MyApp}.dll"; DestDir: {code:GetVST2Dir_64}; Check: Is64BitInstallMode; Components:plugin_vst2_64; Flags: ignoreversion overwritereadonly;
Source: "{#MFX_BuildDir}\VST\Eternal Arps MFX.dll"; DestDir: {code:GetVST2Dir_64}; Check: Is64BitInstallMode; Components:mfx_vst2_64; Flags: ignoreversion overwritereadonly;
Source: "{#MFX_BuildDir}\VST3\Eternal Arps MFX.vst3"; DestDir: "{commoncf64}\VST3\"; Check: Is64BitInstallMode; Components:mfx_vst3_64; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "{#MFX_AAX_BuildDir}\AAX\Eternal Arps MFX.aaxplugin"; DestDir: "{commoncf64}\Avid\Audio\Plug-Ins\"; Check: Is64BitInstallMode; Components:mfx_aax_64; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "{#Plugin_BuildDir}\VST3\{#MyApp}.vst3"; DestDir: "{commoncf64}\VST3\"; Check: Is64BitInstallMode; Components:plugin_vst3_64; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "{#Plugin_BuildDir}\AAX\{#MyApp}.aaxplugin"; DestDir: "{commoncf64}\Avid\Audio\Plug-Ins\"; Check: Is64BitInstallMode; Components:plugin_aax_64;  Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "{#Plugin_BuildDir}\Standalone Plugin\{#MyApp}.exe"; DestDir: "{app}"; Check: Is64BitInstallMode; Components:plugin_standalone_64; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "{#BMIDIInstallerDir}\{#BMIDIInstallerName}"; DestDir: "{app}\Drivers"; Check: Is64BitInstallMode; Components:plugin_standalone_64; Flags: ignoreversion recursesubdirs overwritereadonly;
//Source: "{#PluginScanner_BuildDir}\App\{#PluginScanner}.exe"; DestDir: "{app}"; Check: Is64BitInstallMode; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "..\..\Factory\*"; DestDir:"{#FactoryDir}\"; Flags: ignoreversion recursesubdirs overwritereadonly;
Source: "..\..\Presets\xyPad-v2.xml"; DestDir:"{#RoamingPath}\"; Flags: ignoreversion recursesubdirs overwritereadonly;

[Run]
Filename: "{app}\Drivers\{#BMIDIInstallerName}"; Parameters: "/Silent"; Description: "Installs the virtual MIDI driver"; Flags: skipifdoesntexist; StatusMsg: "Installing the virtual MIDI driver...";  


[Icons]
Name: "{group}\{#MyApp}\{#MyApp} - Standalone App"; Filename: "{app}\{#MyApp}.exe"; Tasks: desktopicon
//Name: "{group}\{#MyApp}\{#PluginScanner}"; Filename: "{app}\{#PluginScanner}.exe"; Tasks: desktopicon

Name: "{userdesktop}\{#MyApp} - Standalone App"; Filename: "{app}\{#MyApp}.exe";

[Code]
var
  OkToCopyLog : Boolean;
  VST2DirPage_64: TInputDirWizardPage;

procedure InitializeWizard;
begin
  if IsWin64 then begin
    VST2DirPage_64 := CreateInputDirPage(wpSelectDir,
    'Confirm 64-Bit VST2 Plugin Directory', '',
    'Select the folder in which setup should install the 64-bit VST2 Plugin, then click Next.',
    False, '');
    VST2DirPage_64.Add('');
    VST2DirPage_64.Values[0] := ExpandConstant('{reg:HKLM\SOFTWARE\VST,VSTPluginsPath|{commonpf64}\Steinberg\VSTPlugins}\');

  end
end;

function GetVST2Dir_64(Param: String): String;
begin
  Result := VST2DirPage_64.Values[0]
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssDone then
    OkToCopyLog := True;
end;

procedure DeinitializeSetup();
begin
  if OkToCopyLog then
    FileCopy (ExpandConstant ('{log}'), ExpandConstant ('{app}\InstallationLogFile.log'), FALSE);
  RestartReplace (ExpandConstant ('{log}'), '');
end;

[InstallDelete]
Type: filesandordirs; Name: "{#FactoryDir}"
Type: files; Name: "{#RoamingPath}\Eternal Arps.settings"
Type: files; Name: "{#RoamingPath}\Plugin Scanner.settings"
Type: files; Name: "{#RoamingPath}\xyPad-v2.settings"

[UninstallDelete]
Type: files; Name: "{app}\InstallationLogFile.log"
Type: dirifempty; Name: "{app}"
Type: files; Name: "{#RoamingPath}\Eternal Arps.settings"
Type: files; Name: "{#RoamingPath}\BlackListedPlugins.txt"
Type: files; Name: "{#RoamingPath}\Plugin Scanner.settings"
Type: files; Name: "{#RoamingPath}\xyPad-v2.settings"