SHELL := cmd.exe
CYGWIN=nontsec
export PATH := C:\Program Files\Microsoft\jdk-17.0.16.8-hotspot\bin;C:\Program Files (x86)\Common Files\Oracle\Java\javapath;C:\Windows\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Program Files (x86)\NVIDIA Corporation\PhysX\Common;C:\Program Files\dotnet\;C:\WINDOWS\system32;C:\WINDOWS;C:\WINDOWS\System32\Wbem;C:\WINDOWS\System32\WindowsPowerShell\v1.0\;C:\Program Files\Cloudflare\Cloudflare WARP\;C:\Program Files\Git\cmd;C:\Program Files (x86)\CODESYS\APInstaller\;C:\ProgramData\chocolatey\bin;C:\Program Files\nodejs\;C:\Program Files (x86)\Yarn\bin\;C:\Users\breno\AppData\Local\Android\Sdk\emulator;C:\Users\breno\AppData\Local\Android\Sdk\platform-tools;C:\Program Files\NVIDIA Corporation\NVIDIA App\NvDLISR;C:\Users\breno\.console-ninja\.bin;C:\Users\breno\AppData\Local\Microsoft\WindowsApps;C:\Users\breno\AppData\Local\Programs\Microsoft VS Code\bin;C:\Users\breno\AppData\Local\gitkraken\bin;C:\Users\breno\AppData\Roaming\npm;C:\Users\breno\AppData\Local\Android\Sdk\emulator;C:\Users\breno\AppData\Local\Android\Sdk\platform-tools;C:\Users\breno\AppData\Local\Programs\DockerDesktop\resources\bin;C:\Program Files (x86)\Common Files\Hilscher GmbH\TLRDecode;C:\Users\breno\AppData\Local\Microsoft\WinGet\Packages\Gyan.FFmpeg_Microsoft.Winget.Source_8wekyb3d8bbwe\ffmpeg-9.0.2-full_build\bin;C:\Users\breno\.console-ninja\.bin;C:\Users\breno\AppData\Local\Microsoft\WindowsApps;C:\Users\breno\AppData\Local\Programs\Microsoft VS Code\bin;C:\Users\breno\AppData\Local\gitkraken\bin;C:\Users\breno\AppData\Roaming\npm;C:\Users\breno\AppData\Local\Android\Sdk\emulator;C:\Users\breno\AppData\Local\Android\Sdk\platform-tools;C:\Users\breno\AppData\Local\Programs\DockerDesktop\resources\bin;C:\Program Files (x86)\Common Files\Hilscher GmbH\TLRDecode;C:\Users\breno\AppData\Local\Microsoft\WinGet\Packages\Gyan.FFmpeg_Microsoft.Winget.Source_8wekyb3d8bbwe\ffmpeg-9.0.2-full_build\bin;C:\Program Files\BRAutomation4\AS412\bin-en\4.12;C:\Program Files\BRAutomation4\AS412\bin-en\4.11;C:\Program Files\BRAutomation4\AS412\bin-en\4.10;C:\Program Files\BRAutomation4\AS412\bin-en\4.9;C:\Program Files\BRAutomation4\AS412\bin-en\4.8;C:\Program Files\BRAutomation4\AS412\bin-en\4.7;C:\Program Files\BRAutomation4\AS412\bin-en\4.6;C:\Program Files\BRAutomation4\AS412\bin-en\4.5;C:\Program Files\BRAutomation4\AS412\bin-en\4.4;C:\Program Files\BRAutomation4\AS412\bin-en\4.3;C:\Program Files\BRAutomation4\AS412\bin-en\4.2;C:\Program Files\BRAutomation4\AS412\bin-en\4.1;C:\Program Files\BRAutomation4\AS412\bin-en\4.0;C:\Program Files\BRAutomation4\AS412\bin-en
export AS_BUILD_MODE := Rebuild
export AS_VERSION := 4.12.10.39
export AS_WORKINGVERSION := 4.12
export AS_COMPANY_NAME :=  
export AS_USER_NAME := breno
export AS_PATH := C:/Program Files/BRAutomation4/AS412
export AS_BIN_PATH := C:/Program Files/BRAutomation4/AS412/bin-en
export AS_PROJECT_PATH := C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira
export AS_PROJECT_NAME := PLANTA_LCPIC
export AS_SYSTEM_PATH := C:/Program\ Files/BRAutomation4/AS/System
export AS_VC_PATH := C:/Program\ Files/BRAutomation4/AS412/AS/VC
export AS_TEMP_PATH := C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Temp
export AS_CONFIGURATION := Config1
export AS_BINARIES_PATH := C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Binaries
export AS_GNU_INST_PATH := C:/Program\ Files/BRAutomation4/AS412/AS/GnuInst/V4.1.2
export AS_GNU_BIN_PATH := C:/Program\ Files/BRAutomation4/AS412/AS/GnuInst/V4.1.2/4.9/bin
export AS_GNU_INST_PATH_SUB_MAKE := C:/Program Files/BRAutomation4/AS412/AS/GnuInst/V4.1.2
export AS_GNU_BIN_PATH_SUB_MAKE := C:/Program Files/BRAutomation4/AS412/AS/GnuInst/V4.1.2/4.9/bin
export AS_INSTALL_PATH := C:/Program\ Files/BRAutomation4/AS412
export WIN32_AS_PATH := "C:\Program Files\BRAutomation4\AS412"
export WIN32_AS_BIN_PATH := "C:\Program Files\BRAutomation4\AS412\bin-en"
export WIN32_AS_PROJECT_PATH := "C:\projects\Palmeira\Palmeira\PLANTA_LCPIC\Palmeira"
export WIN32_AS_SYSTEM_PATH := "C:\Program Files\BRAutomation4\AS\System"
export WIN32_AS_VC_PATH := "C:\Program Files\BRAutomation4\AS412\AS\VC"
export WIN32_AS_TEMP_PATH := "C:\projects\Palmeira\Palmeira\PLANTA_LCPIC\Palmeira\Temp"
export WIN32_AS_BINARIES_PATH := "C:\projects\Palmeira\Palmeira\PLANTA_LCPIC\Palmeira\Binaries"
export WIN32_AS_GNU_INST_PATH := "C:\Program Files\BRAutomation4\AS412\AS\GnuInst\V4.1.2"
export WIN32_AS_GNU_BIN_PATH := "C:\Program Files\BRAutomation4\AS412\AS\GnuInst\V4.1.2\bin"
export WIN32_AS_INSTALL_PATH := "C:\Program Files\BRAutomation4\AS412"

.suffixes:

ProjectMakeFile:

	@'$(AS_BIN_PATH)/4.9/BR.AS.AnalyseProject.exe' '$(AS_PROJECT_PATH)/PLANTA_LCPIC.apj' -t '$(AS_TEMP_PATH)' -c '$(AS_CONFIGURATION)' -o '$(AS_BINARIES_PATH)'   -sfas -buildMode 'Rebuild'   

