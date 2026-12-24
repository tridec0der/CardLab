@echo off
setlocal
pushd "%~dp0" || exit /b 1
python prepare.py %* || goto failed
cl /nologo /utf-8 /std:c++17 /MT /EHsc /O2 /W3 /Iout /Foout\panel.obj /LD panel.cpp user32.lib gdi32.lib /link /out:out\CardLabPanel.asi || goto failed
cl /nologo /utf-8 /std:c++17 /MT /EHsc /Iout /Foout\smoke.obj smoke.cpp /Fe:out\smoke.exe || goto failed
pushd out
smoke.exe
set result=%errorlevel%
popd
if not "%result%"=="0" goto failed
if /i "%~3"=="--release" (
  "%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /optimize+ /resource:out\files.sha256,list /out:out\Install.exe ..\Setup.cs || goto failed
  copy /y out\Install.exe out\Uninstall.exe >nul || goto failed
)
popd
exit /b 0
:failed
popd
exit /b 1
