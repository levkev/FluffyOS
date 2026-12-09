#!/bin/sh
set -eu
if [ "$#" -lt 1 ] || [ "$#" -gt 2 ] || [ "${2:---multipart}" != "--multipart" ]; then
    printf '%s\n' 'Usage: build-bridge-test-fixtures.sh NEW_FIXTURE_DIRECTORY [--multipart]' >&2
    exit 2
fi
mkdir -- "$1"
cd -- "$1"
cat > friendly.c <<'EOF'
#include <windows.h>
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show)
{
    MessageBoxW(NULL, L"Fluffy Bridge started this Windows application.", L"Fluffy Bridge Demo", MB_OK);
    return 0;
}
EOF
x86_64-w64-mingw32-gcc -mwindows -o BridgeDemo.exe friendly.c
cat > bridge-demo.wxs <<'EOF'
<?xml version="1.0"?>
<Wix xmlns="http://schemas.microsoft.com/wix/2006/wi">
  <Product Id="05D82F49-645A-4B52-ADFE-D2A906242660" Name="Fluffy Bridge Demo"
           Language="1033" Version="1.0.0" Manufacturer="FluffyOS test"
           UpgradeCode="22D3E627-BC1B-4ED9-9BF9-460E8E877568">
    <Package InstallerVersion="200" Compressed="yes" InstallScope="perUser"/>
    <MediaTemplate EmbedCab="yes"/>
    <Directory Id="TARGETDIR" Name="SourceDir">
      <Directory Id="LocalAppDataFolder">
        <Directory Id="INSTALLDIR" Name="Fluffy Bridge Demo">
          <Component Id="DemoApp" Guid="DB7F4E72-E3B5-4A60-9752-4C6EA62769E2">
            <File Id="DemoExecutable" Source="BridgeDemo.exe"/>
            <RegistryValue Root="HKCU" Key="Software\FluffyOS\BridgeDemo"
                Name="Installed" Type="integer" Value="1" KeyPath="yes"/>
          </Component>
        </Directory>
      </Directory>
      <Directory Id="ProgramMenuFolder">
        <Component Id="DemoShortcut" Guid="1EF15EE2-C194-4B6A-AB36-893318A34637">
          <Shortcut Id="DemoStartMenu" Name="Fluffy Bridge Demo" Target="[INSTALLDIR]BridgeDemo.exe"/>
          <RegistryValue Root="HKCU" Key="Software\FluffyOS\BridgeDemo"
              Name="Shortcut" Type="integer" Value="1" KeyPath="yes"/>
        </Component>
      </Directory>
    </Directory>
    <Feature Id="Demo" Title="Fluffy Bridge Demo" Level="1">
      <ComponentRef Id="DemoApp"/>
      <ComponentRef Id="DemoShortcut"/>
    </Feature>
  </Product>
</Wix>
EOF
wixl -o BridgeDemo.msi bridge-demo.wxs
file -b --mime-type BridgeDemo.exe BridgeDemo.msi
xdg-mime query filetype BridgeDemo.exe
xdg-mime query filetype BridgeDemo.msi

if [ "$#" -eq 2 ]; then
    sed 's/<MediaTemplate EmbedCab="yes"\//<Media Id="1" Cabinet="BridgePayload.cab" EmbedCab="no"\//' \
        bridge-demo.wxs > bridge-multipart.wxs
    wixl -o BridgeMultipart.msi bridge-multipart.wxs
    cp BridgeDemo.exe DemoExecutable
    gcab -c BridgePayload.cab DemoExecutable
    rm -- DemoExecutable
fi
