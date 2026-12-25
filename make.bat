@echo off
rem make with the toolchain that Tools\setup\windows.bat installed, for PowerShell and the command
rem prompt:   .\make px4_sitl_sih sihsim_quadx
rem PX4_TOOLCHAIN selects another one than GCC: msvc or clang. Each has its own build folder, for
rem example build\px4_sitl_sih_msvc.
setlocal
if not defined PX4_TOOLCHAIN set "PX4_TOOLCHAIN=default"
if /i "%PX4_TOOLCHAIN%"=="gcc" set "PX4_TOOLCHAIN=default"
set "px4_setup=%~dp0Tools\setup\windows"
set "px4_build="
if /i not "%PX4_TOOLCHAIN%"=="default" set "px4_build=BUILD_DIR_SUFFIX=_%PX4_TOOLCHAIN%"
if not exist "%px4_setup%\.pixi\envs\%PX4_TOOLCHAIN%\conda-meta" goto :not_installed

"%px4_setup%\.pixi\bin\pixi.exe" run --frozen --environment %PX4_TOOLCHAIN% --manifest-path "%px4_setup%\pixi.toml" make --no-print-directory -C "%~dp0." %px4_build% %*
exit /b %ERRORLEVEL%

:not_installed
set "option= %PX4_TOOLCHAIN%"
if /i "%PX4_TOOLCHAIN%"=="default" set "option="
echo The toolchain "%PX4_TOOLCHAIN%" is not installed. Run this once, it needs no administrator rights: 1>&2
echo     .\Tools\setup\windows.bat%option% 1>&2
exit /b 1
