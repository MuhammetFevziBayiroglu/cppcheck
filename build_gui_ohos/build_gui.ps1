param(
    [Parameter(Mandatory, HelpMessage = "Qt OHOS bin directory (contains qmake.exe, lrelease.exe)")]
    [string]$QtDir,

    [Parameter(HelpMessage = "Path to mingw32-make.exe")]
    [string]$MakeTool,

    [Parameter(HelpMessage = "Path to gui.pro")]
    [string]$ProFile = "..\gui\gui.pro",

    [Parameter(HelpMessage = "DevEco Studio install directory root")]
    [string]$DevecoRoot
)

if (-not $MakeTool) {
    $MakeTool = Join-Path (Split-Path $QtDir -Parent) "mingw\bin\mingw32-make.exe"
}

if (-not $DevecoRoot) {
    $envPath = ${env:DevEco Studio}
    if (-not $envPath) {
        Write-Error "DevEco Studio not found. Provide -DevecoRoot or set DevEco Studio environment variable."
        exit 1
    }
    $DevecoRoot = Split-Path -Parent $envPath
}

$fso = New-Object -ComObject Scripting.FileSystemObject
$deveco_short = $fso.GetFolder($DevecoRoot).ShortPath
$env:OHOS_SDK_PATH = "$deveco_short\sdk\default\openharmony"
$env:NATIVE_OHOS_SDK = "$deveco_short\sdk\default\openharmony\native"

$lrelease = Join-Path $QtDir "lrelease.exe"
$qmake = Join-Path $QtDir "qmake.exe"

Get-ChildItem (Join-Path (Split-Path $ProFile -Parent) "*.ts") | ForEach-Object {
    & $lrelease $_.FullName
}

& $qmake $ProFile
& $MakeTool
