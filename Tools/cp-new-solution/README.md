CP New Solution - VS Code extension
===================================

What it does
----------------------
Run "CP: New solution" (Command Palette, the Source Control title-bar button, or the CP Solutions panel in the left activity bar). It does:
	1. Takes a "Problem Name" string.
	2. Copies "Solving/main.cpp" to "Solving/problem_name.cpp"
	3. Resets "Solving/main.cpp" to "Templates/template.cpp"
	4. Fills the Source Control box with: "Finished \"problem name\" on "
(The name is lowercased automatically.)

Requirements in the repo you open in VS Code:
  Solving/main.cpp
  Templates/template.cpp

Installing
----------------------
1. Close VS Code
2. Run the installer:
Windows:
	double-click install.bat
	in PowerShell from this folder: powershell -ExecutionPolicy Bypass -File .\install.ps1
macOS / Linux:
	bash install.sh

Install Location
----------------------
Windows:      %USERPROFILE%\.vscode\extensions\local.cp-new-solution-<version>
macOS/Linux:  ~/.vscode/extensions/local.cp-new-solution-<version>
(Regular VS Code only. VS Code Insiders and VSCodium use different folders.)

Updating
----------------------
Edit the files in this folder (not the installed copy), then rerun the installer. Any older local.cp-new-solution-* folder in the VS Code extensions directory is deleted.

Uninstalling
----------------------
Delete the local.cp-new-solution-<version> folder and restart VS Code.
