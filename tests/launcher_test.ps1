$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/../packaging/windows/Launch-HighTide.ps1"
# Isolate the mutex from any installed copy running during this test.
function Get-Content { '{"version":"1.0.0","signerThumbprint":"trusted"}' }
function Invoke-RestMethod {
    $events.Add('check')
    if ($case -eq 'offline') { throw 'offline' }
    $tag = if ($case -eq 'same') { 'v1.0.0' } else { 'v1.1.0' }
    $url = "https://github.com/Dcush05/Hudson-River-Tide-Simulation/releases/download/$tag/HighTide-Setup.exe"
    if ($case -eq 'url') { $url += '.wrong' }
    $digest = 'sha256:e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855'
    @{ tag_name=$tag; assets=@(@{ name='HighTide-Setup.exe'; browser_download_url=$url; digest=$digest }) }
}
function Invoke-WebRequest($Uri, $OutFile) {
    $events.Add('download')
    $script:download = $OutFile
    [IO.File]::WriteAllText($OutFile, '')
    if ($case -eq 'hash') { [IO.File]::WriteAllText($OutFile, 'changed') }
}
function Get-AuthenticodeSignature {
    $signer = if ($case -eq 'signer') { 'wrong' } else { 'trusted' }
    @{Status='Valid'; SignerCertificate=@{Thumbprint=$signer}}
}
function Start-Process($FilePath) {
    if ($FilePath -eq $executable) {
        $events.Add('app')
        $app = [pscustomobject]@{HasExited=$false}
        $app | Add-Member ScriptMethod Refresh {}
        $app | Add-Member ScriptMethod CloseMainWindow { $events.Add('close'); return $true }
        $app | Add-Member ScriptMethod WaitForExit { if ($args.Count) { return $true } }
        return $app
    }
    $events.Add('setup')
    return @{ExitCode=[int]($case -eq 'failure')}
}
function Show-LauncherDialog($Message,$Title) {
    $events.Add($Title)
    if ($case -eq 'later') { return 'No' }
    return 'Yes'
}
$base = 'app check download'
$restart = "$base Restart to update close setup"
$cases = @{
    same='app check'; offline='app check'; url='app check'; hash=$base; signer=$base
    later="$base Restart to update"; success="$restart app"; failure="$restart High Tide update failed app"
}
foreach ($case in $cases.Keys) {
    $events = New-Object 'System.Collections.Generic.List[string]'
    $script:download = $null
    Invoke-HighTideLauncher -MutexName "HighTide.Test.$PID" -WarningAction SilentlyContinue
    if (($events -join ' ') -ne $cases[$case]) { throw "$case unexpected events $events" }
    if ($script:download -and (Test-Path -LiteralPath $script:download)) { throw "$case leaked package" }
}
Write-Output "$($cases.Count) launcher checks passed"
