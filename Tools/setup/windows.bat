@echo off
rem Installs the toolchain to build PX4 SITL on Windows 10 and 11 (x64):
rem
rem   .\Tools\setup\windows.bat          GCC, needs nothing else
rem   .\Tools\setup\windows.bat msvc     Visual C++ of an installed Visual Studio 2022 or Build Tools
rem   .\Tools\setup\windows.bat clang    Clang with the headers and libraries of that Visual Studio
rem
rem Then build with .\make, for example: .\make px4_sitl_sih sihsim_quadx
rem
rem No administrator rights, no change to PATH or the registry: everything goes to
rem Tools\setup\windows\.pixi, and downloaded packages to %LOCALAPPDATA%\rattler\cache. Delete both
rem to uninstall. A batch file, because PowerShell doesn't run scripts until its policy is changed.
setlocal
set "PIXI_VERSION=0.87.0"
set "PIXI_SHA256=1228849939ff63824c5747942f3b18afa6d8daca3803eab22e34f7e9a0587420"

set "toolchain=%~1"
if not defined toolchain set "toolchain=default"
if /i "%toolchain%"=="gcc" set "toolchain=default"
if /i not "%toolchain%"=="default" if /i not "%toolchain%"=="msvc" if /i not "%toolchain%"=="clang" (
	echo Unknown toolchain "%toolchain%", choose gcc, msvc or clang. 1>&2
	exit /b 1
)

set "dir=%~dp0windows"
set "bin=%dir%\.pixi\bin"
set "zip=%bin%\pixi-%PIXI_VERSION%.zip"

if not exist "%bin%\pixi-%PIXI_VERSION%.ok" (
	echo [windows.bat] Downloading Pixi %PIXI_VERSION%
	if not exist "%bin%" mkdir "%bin%"
	"%SystemRoot%\System32\curl.exe" --fail --location --silent --show-error --retry 3 --output "%zip%" ^
		"https://github.com/prefix-dev/pixi/releases/download/v%PIXI_VERSION%/pixi-x86_64-pc-windows-msvc.zip" || goto :download_failed
	"%SystemRoot%\System32\certutil.exe" -hashfile "%zip%" SHA256 | "%SystemRoot%\System32\findstr.exe" /i /x "%PIXI_SHA256%" >nul || goto :wrong_file
	"%SystemRoot%\System32\tar.exe" -xf "%zip%" -C "%bin%" || goto :wrong_file
	del "%zip%"
	type nul > "%bin%\pixi-%PIXI_VERSION%.ok"
)

echo [windows.bat] Installing the toolchain "%toolchain%"
"%bin%\pixi.exe" install --locked --environment %toolchain% --manifest-path "%dir%\pixi.toml" || goto :install_failed

if /i not "%toolchain%"=="default" (
	"%bin%\pixi.exe" run --frozen --environment %toolchain% --manifest-path "%dir%\pixi.toml" where.exe cl.exe >nul 2>&1 || goto :no_visual_studio
)

echo.
echo [windows.bat] All set. Build PX4 and fly a simulated quadrotor with:
if /i not "%toolchain%"=="default" echo     set PX4_TOOLCHAIN=%toolchain%            ^(PowerShell: $env:PX4_TOOLCHAIN = '%toolchain%'^)
echo     .\make px4_sitl_sih sihsim_quadx
exit /b 0

:download_failed
echo [windows.bat] Pixi could not be downloaded from github.com, see the message above. 1>&2
exit /b 1

:wrong_file
del "%zip%" 2>nul
echo [windows.bat] The downloaded Pixi is not the expected file and was deleted. Run this again. 1>&2
echo If it happens again, something between this computer and github.com changes downloads. 1>&2
exit /b 1

:install_failed
echo [windows.bat] The toolchain could not be installed, see the message above. 1>&2
exit /b 1

:no_visual_studio
echo [windows.bat] Visual C++ was not found. Install Visual Studio 2022 or its Build Tools with the 1>&2
echo workload "Desktop development with C++", or use GCC: .\Tools\setup\windows.bat 1>&2
exit /b 1
