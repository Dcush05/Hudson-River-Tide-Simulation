$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Windows.Forms
$executable = Join-Path $PSScriptRoot 'HudRiverTideSim.exe'
$configFile = Join-Path $PSScriptRoot 'update-config.json'
$releaseApi = 'https://api.github.com/repos/Dcush05/Hudson-River-Tide-Simulation/releases/latest'
$packageName = 'HighTide-Setup.exe'
function Show-LauncherDialog($Message, $Title, $Buttons = 'OK', $Icon = 'None', $Default = 'Button1') {
    [System.Windows.Forms.MessageBox]::Show($Message, $Title, $Buttons, $Icon, $Default)
}

function Start-HighTide {
    Start-Process -FilePath $executable -WorkingDirectory $PSScriptRoot -PassThru
}

function Invoke-HighTideLauncher {
    [CmdletBinding()]
    param([string]$MutexName = 'Local\HighTide.InstalledLauncher')
    $checkedPackage = $null
    $launcherMutex = New-Object System.Threading.Mutex($false, $MutexName)
    $ownsMutex = $false

    try {
        try { $ownsMutex = $launcherMutex.WaitOne(0) }
        catch [System.Threading.AbandonedMutexException] { $ownsMutex = $true }
        if (!$ownsMutex) { return }

        $appProcess = Start-HighTide
        try {
            $config = Get-Content -LiteralPath $configFile -Raw | ConvertFrom-Json
            if ($config.signerThumbprint) {
                [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
                $release = Invoke-RestMethod -Uri $releaseApi -TimeoutSec 15 -UserAgent 'HighTide-WindowsUpdater'
                if ($release.tag_name -match '^v(\d+\.\d+\.\d+)$' -and
                    [version]$Matches[1] -gt [version]$config.version -and !$appProcess.HasExited) {
                    $asset = @($release.assets | Where-Object name -EQ $packageName)
                    $expectedUrl = "https://github.com/Dcush05/Hudson-River-Tide-Simulation/releases/download/$($release.tag_name)/$packageName"
                    if ($asset.Count -ne 1 -or $asset[0].browser_download_url -cne $expectedUrl -or
                        $asset[0].digest -notmatch '^sha256:([0-9a-fA-F]{64})$') {
                        throw 'The release is missing a verifiable Windows installer.'
                    }
                    $expectedDigest = $Matches[1]
                    $checkedPackage = Join-Path $env:TEMP ("HighTide-Update-" + [guid]::NewGuid() + ".exe")
                    Invoke-WebRequest -Uri $expectedUrl -OutFile $checkedPackage -UseBasicParsing -TimeoutSec 90
                    $hash = (Get-FileHash -LiteralPath $checkedPackage -Algorithm SHA256).Hash
                    $signature = Get-AuthenticodeSignature -LiteralPath $checkedPackage
                    if ($hash -ne $expectedDigest -or $signature.Status -ne 'Valid' -or
                        $signature.SignerCertificate.Thumbprint -ne $config.signerThumbprint) {
                        throw 'The downloaded installer failed signature or integrity verification.'
                    }

                    if (!$appProcess.HasExited) {
                        $answer = Show-LauncherDialog "High Tide $($release.tag_name) is ready. Restart High Tide now?" 'Restart to update' 'YesNo' 'Information' 'Button2'
                        if ($answer -eq 'Yes') {
                            if (!$appProcess.HasExited) {
                                $appProcess.Refresh()
                                if (!$appProcess.CloseMainWindow() -or !$appProcess.WaitForExit(15000)) {
                                    $null = Show-LauncherDialog 'Close High Tide and relaunch to try again.' 'High Tide could not restart'
                                    $appProcess.WaitForExit()
                                    return
                                }
                            }
                            try {
                                $setup = Start-Process -FilePath $checkedPackage -WindowStyle Hidden -ArgumentList @(
                                    '/SP-', '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART',
                                    '/NOCLOSEAPPLICATIONS', '/NORESTARTAPPLICATIONS', '/RESTARTEXITCODE=8'
                                ) -Wait -PassThru
                                if ($setup.ExitCode -ne 0) { throw "Installer exited with code $($setup.ExitCode)." }
                            } catch {
                                $null = Show-LauncherDialog $_.Exception.Message 'High Tide update failed'
                            } finally {
                                $appProcess = Start-HighTide
                            }
                        }
                    }
                }
            }
        } catch {
            # Network or release errors must not interrupt the running simulation.
            Write-Warning $_.Exception.Message
        }
        $appProcess.WaitForExit()
    } catch {
        $null = Show-LauncherDialog $_.Exception.Message 'High Tide could not start'
    } finally {
        if ($checkedPackage) { Remove-Item -LiteralPath $checkedPackage -ErrorAction SilentlyContinue }
        if ($ownsMutex) { $launcherMutex.ReleaseMutex() }
        $launcherMutex.Dispose()
    }
}

if ($MyInvocation.InvocationName -ne '.') { Invoke-HighTideLauncher }
