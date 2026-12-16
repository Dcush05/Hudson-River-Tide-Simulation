param(
    [Parameter(Mandatory)]
    [ValidatePattern('^\d+\.\d+\.\d+$')]
    [string]$Version,
    [string]$SignerThumbprint,
    [string]$ZlibPath,
    [string]$InnoCompiler,
    [string]$TimestampUrl = 'http://timestamp.digicert.com',
    [switch]$UnsignedPreview,
    [switch]$StageOnly
)

$ErrorActionPreference = 'Stop'
if (!$UnsignedPreview -and $SignerThumbprint -notmatch '^[a-fA-F0-9]{40}$') {
    throw 'Provide the release signing certificate thumbprint, or use -UnsignedPreview for local testing.'
}
if ($UnsignedPreview -and $SignerThumbprint) { throw 'Use either a signing certificate or -UnsignedPreview.' }
if (!$StageOnly -and !$InnoCompiler) {
    $compiler = Get-Command ISCC.exe -ErrorAction SilentlyContinue
    if ($compiler) { $InnoCompiler = $compiler.Source }
    else {
        $InnoCompiler = @(
            "${env:ProgramFiles}\Inno Setup 7\ISCC.exe",
            "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe",
            "$env:LOCALAPPDATA\Programs\Inno Setup 7\ISCC.exe",
            "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
        ) | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
    }
}
if (!$StageOnly -and (!$InnoCompiler -or !(Test-Path -LiteralPath $InnoCompiler))) {
    throw 'Inno Setup compiler unavailable. Install Inno Setup or pass -InnoCompiler with the path to ISCC.exe.'
}

function Invoke-ReleaseTool([string]$Tool, [string[]]$Arguments, [string]$Failure) {
    # Windows PowerShell treats redirected compiler warnings as error records.
    $ErrorActionPreference = 'Continue'
    & $Tool @Arguments 2>&1 | ForEach-Object { "$_" }
    if ($LASTEXITCODE -ne 0) { throw "$Failure (exit $LASTEXITCODE)" }
}

$root = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
Push-Location $root
try {
    if (!$ZlibPath) {
        $zlib = Get-Command zlib1.dll -ErrorAction SilentlyContinue | Select-Object -First 1
        if ($zlib) { $ZlibPath = $zlib.Source }
    }
    if (!$ZlibPath -or !(Test-Path -LiteralPath $ZlibPath -PathType Leaf)) {
        throw 'Pass -ZlibPath with the x64 zlib1.dll required by the bundled libcurl.'
    }
    $ZlibPath = (Resolve-Path -LiteralPath $ZlibPath).Path

    $runtime = $null
    if ($env:VCINSTALLDIR) {
        $runtime = Get-ChildItem -Path (Join-Path $env:VCINSTALLDIR 'Redist/MSVC/*/x64/Microsoft.VC*.CRT/vcruntime140.dll') |
            Sort-Object LastWriteTime -Descending | Select-Object -First 1
    }
    if (!$runtime) { throw 'Run from a Visual Studio developer shell with the MSVC x64 redistributable files installed.' }

    $signToolPath = $null
    if (!$UnsignedPreview -and !$StageOnly) {
        $signTool = Get-Command signtool.exe -ErrorAction SilentlyContinue
        if ($signTool) { $signToolPath = $signTool.Source }
        elseif ($env:WindowsSdkDir) {
            $signToolPath = Get-ChildItem -Path (Join-Path $env:WindowsSdkDir 'bin/*/x64/signtool.exe') |
                Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
        }
        if (!$signToolPath) { throw 'Windows SDK signtool.exe is required to sign the installer.' }
    }

    Invoke-ReleaseTool cmd.exe @('/d', '/c', 'bbuild.bat native') 'Native build failed'
    $native = Join-Path $root 'build/native'
    $builtExe = (Get-Content (Join-Path $native 'latest-native.txt') -Raw).Trim()
    if ($builtExe -notmatch '^HudRiverTideSim-build-\d+-\d+\.exe$') { throw 'Unexpected native output filename.' }

    foreach ($file in @((Join-Path $native $builtExe), (Join-Path $native 'libcurl.dll'), $ZlibPath)) {
        $pe = [IO.File]::OpenRead($file)
        try {
            $reader = New-Object IO.BinaryReader($pe)
            $pe.Position = 60
            $pe.Position = $reader.ReadInt32() + 4
            if ($reader.ReadUInt16() -ne 0x8664) { throw "$file is not an x64 binary." }
        } finally { $pe.Dispose() }
    }
    $flavor = if ($UnsignedPreview) { "v$Version-preview" } else { "v$Version" }
    $output = Join-Path $root "build/installer/$flavor"
    $stage = Join-Path $output ("stage-" + [guid]::NewGuid())
    $payload = Join-Path $stage "payload"
    $null = New-Item -ItemType Directory -Path (Join-Path $payload 'assets') -Force
    Copy-Item -LiteralPath (Join-Path $native $builtExe) -Destination (Join-Path $payload 'HudRiverTideSim.exe')
    Copy-Item -LiteralPath $ZlibPath -Destination (Join-Path $payload 'zlib1.dll')
    Copy-Item -LiteralPath (Join-Path $native 'libcurl.dll'), $runtime.FullName,
        (Join-Path $PSScriptRoot 'Launch-HighTide.ps1') -Destination $payload
    $assets = @(
        'Baloo2_Bold.ttf', 'TheBattery.obj', 'TheBattery.mtl', 'tbtext.png',
        'default.obj', 'default.mtl', 'defaulttext.png', 'beacon.obj', 'beacon.mtl',
        'rvd.obj', 'rvd.mtl', 'tp.obj', 'tp.mtl', 'tptext.png',
        'Baloo2.ttf', 'icons.png', 'low-polytestterrain.obj', 'low-polytestterrain.mtl',
        'shader.vs', 'shader.fs', 'ui_shader.vs', 'ui_shader.fs', 'font_shader.vs', 'font_shader.fs'
    )
    foreach ($asset in $assets) {
        Copy-Item -LiteralPath (Join-Path $native "assets/$asset") -Destination (Join-Path $payload 'assets')
    }
    Copy-Item -LiteralPath (Join-Path $root 'include/curl/COPYING') -Destination (Join-Path $payload 'libcurl-LICENSE.txt')
    Copy-Item -LiteralPath (Join-Path $native 'assets/Baloo_2/OFL.txt') -Destination (Join-Path $payload 'assets/Baloo2-LICENSE.txt')
    @{ version = $Version; signerThumbprint = $SignerThumbprint } | ConvertTo-Json |
        Set-Content -LiteralPath (Join-Path $payload 'update-config.json') -Encoding ascii
    if ($StageOnly) { Write-Output "Staged desktop files: $payload"; return }

    Invoke-ReleaseTool $InnoCompiler @("/DReleaseVersion=$Version", "/DPayload=$payload", "/O$stage", (Join-Path $PSScriptRoot 'HighTide.iss')) 'Inno Setup failed to compile the installer'
    $builtSetup = Join-Path $stage 'HighTide-Setup.exe'
    if (!$UnsignedPreview) {
        Invoke-ReleaseTool $signToolPath @('sign', '/sha1', $SignerThumbprint, '/fd', 'SHA256', '/tr', $TimestampUrl, '/td', 'SHA256', $builtSetup) 'Installer signing failed'
        $signature = Get-AuthenticodeSignature -LiteralPath $builtSetup
        if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Thumbprint -ne $SignerThumbprint) {
            throw 'The signed installer could not be verified.'
        }
    }
    $installer = Join-Path $output 'HighTide-Setup.exe'
    Move-Item -LiteralPath $builtSetup -Destination $installer -Force
    Write-Output "Installer: $installer"
} finally {
    Pop-Location
}
