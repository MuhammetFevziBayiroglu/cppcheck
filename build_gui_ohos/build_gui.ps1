$env:OHOS_SDK_PATH="C:\DevEcoStudio\sdk\default\openharmony"
$env:NATIVE_OHOS_SDK="C:\DevEcoStudio\sdk\default\openharmony\native"

# Ensure we run from the script directory
Push-Location $PSScriptRoot

try {
    C:\Users\person\Downloads\qt\script\work\output\Qt5.15.12-ohos15-arm64-v8a\bin\qmake.exe ..\gui\gui.pro
    if ($LASTEXITCODE -ne 0) { throw "qmake failed with exit code $LASTEXITCODE" }

    C:\Users\person\Downloads\qt\script\work\mingw\bin\mingw32-make.exe
    if ($LASTEXITCODE -ne 0) { throw "make failed with exit code $LASTEXITCODE" }

    Write-Host "BUILD SUCCESS"
} finally {
    Pop-Location
}
