# Installs the CP New Solution extension into VS Code (Windows).
$src = $PSScriptRoot
$ver = (Get-Content "$src\package.json" -Raw | ConvertFrom-Json).version
$extDir = Join-Path $env:USERPROFILE ".vscode\extensions"
$dest = Join-Path $extDir "local.cp-new-solution-$ver"

New-Item -ItemType Directory -Path $extDir -Force | Out-Null
# remove older copies
Get-ChildItem $extDir -Directory -Filter "local.cp-new-solution-*" | Remove-Item -Recurse -Force
New-Item -ItemType Directory -Path "$dest\media" -Force | Out-Null
Copy-Item "$src\package.json", "$src\extension.js" $dest
Copy-Item "$src\media\icon.svg" "$dest\media"
Write-Host "Installed to $dest"
Write-Host "Fully restart VS Code to load it."
