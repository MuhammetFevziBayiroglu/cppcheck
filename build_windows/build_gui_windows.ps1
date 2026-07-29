param(
    [Parameter(Mandatory, HelpMessage = "Qt bin directory (contains qmake.exe)")]
    [string]$QtDir,

    [Parameter(Mandatory, HelpMessage = "Path to mingw32-make.exe")]
    [string]$MakeTool,

    [Parameter(HelpMessage = "Path to gui.pro")]
    [string]$ProFile = "..\gui\gui.pro"
)

$makeDir = Split-Path $MakeTool -Parent
$env:Path = "$QtDir;$makeDir;$env:Path"

$qmake = Join-Path $QtDir "qmake.exe"

& $qmake $ProFile
& $MakeTool
