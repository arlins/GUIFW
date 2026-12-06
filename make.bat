@echo off

set build_dir=build
set src_dir=.

IF EXIST %build_dir% (rd /s /q %build_dir%) 

:: -A Win32
cmake -B %build_dir% -S %src_dir% -A x64

copy /y .\.editorconfig %build_dir%\.editorconfig

pause