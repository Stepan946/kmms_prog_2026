@echo off

::
:: Вид сборки / суффикс в названии каталога сборки
::
:: "Ninja" / "ninja"
:: "Visual Studio 17 2022" / "visual_studio"
::
set BUILD_TYPE=Ninja

set BUILD_SUFFIX=ninja

chcp 65001

set BUILD_FOLDER=build_%BUILD_SUFFIX%
set SOURCE_FOLDER=src

pushd "%~dp0" || exit /b 1
cmake -S "%SOURCE_FOLDER%" -B "%BUILD_FOLDER%" -G "%BUILD_TYPE%" -DCMAKE_BUILD_TYPE=Release
if not errorlevel 1 cmake --build "%BUILD_FOLDER%"
set BUILD_RESULT=%ERRORLEVEL%
popd
exit /b %BUILD_RESULT%
