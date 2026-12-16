param([Parameter(Mandatory)][string]$IndexPath)

$ErrorActionPreference = 'Stop'
$index = (Resolve-Path -LiteralPath $IndexPath).Path
$html = [IO.File]::ReadAllText($index)
$link = @'
<p id="high-tide-windows-download" class="emscripten">
  <a href="https://github.com/Dcush05/Hudson-River-Tide-Simulation/releases">High Tide Windows releases</a>
</p>
<script id="high-tide-windows-download-script">
  const windowsDownload = document.querySelector('#high-tide-windows-download a');
  fetch('https://api.github.com/repos/Dcush05/Hudson-River-Tide-Simulation/releases/latest')
    .then(response => response.ok ? response.json() : null)
    .then(release => {
      if (release && release.assets.some(asset => asset.name === 'HighTide-Setup.exe')) {
        windowsDownload.href = 'https://github.com/Dcush05/Hudson-River-Tide-Simulation/releases/latest/download/HighTide-Setup.exe';
        windowsDownload.textContent = 'Download High Tide for Windows (64-bit)';
      }
    })
    .catch(() => {});
</script>
'@
$existing = [regex]::Match($html, '(?s)<p id="high-tide-windows-download".*?</p>(?:\s*<script id="high-tide-windows-download-script">.*?</script>)?')
if ($existing.Success) {
    $html = $html.Remove($existing.Index, $existing.Length).Insert($existing.Index, $link)
} else {
    $body = [regex]::Match($html, '<body\b[^>]*>', 'IgnoreCase')
    if (!$body.Success) { throw 'Could not find the body in the browser app HTML.' }
    $html = $html.Insert($body.Index + $body.Length, [Environment]::NewLine + $link)
}
[IO.File]::WriteAllText($index, $html)
