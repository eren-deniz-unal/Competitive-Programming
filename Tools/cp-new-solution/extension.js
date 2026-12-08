const vscode = require('vscode');
const fs = require('fs');
const path = require('path');
const crypto = require('crypto');

const MAIN = ['Solving', 'main.cpp'];
const TEMPLATE = ['Templates', 'template.cpp'];
const BAD_CHARS = /[\\/:*?"<>|]/;

const clean = (s) => s.replace(/[\\/:*?"<>|;]/g, '').replace(/[,._\-]/g, ' ').replace(/\s+/g, ' ').trim().toLowerCase();
const samePath = (a, b) => path.relative(a, b) === '';

function findRoot() {
  for (const f of vscode.workspace.workspaceFolders || []) {
    if (fs.existsSync(path.join(f.uri.fsPath, ...MAIN))) {
      return f.uri.fsPath;
    }
  }
  return undefined;
}

async function setCommitMessage(root, msg) {
  try {
    const gitExt = vscode.extensions.getExtension('vscode.git');
    if (!gitExt) return false;
    const exports = gitExt.isActive ? gitExt.exports : await gitExt.activate();
    const api = exports.getAPI(1);
    const repos = api.repositories;
    const repo =
      repos.find((r) => samePath(r.rootUri.fsPath, root)) ||
      repos.find((r) => !path.relative(r.rootUri.fsPath, root).startsWith('..'));
    if (!repo) return false;
    repo.inputBox.value = msg;
    return true;
  } catch (e) {
    return false;
  }
}

// Core logic shared by the command and the sidebar panel.
// Returns { ok, message } and never throws.
async function createSolution(rawName) {
  const name = clean(rawName || '');
  if (!name) return { ok: false, message: 'Enter a name.' };
  if (BAD_CHARS.test(name)) {
    return { ok: false, message: 'Name contains characters not allowed in file names.' };
  }

  const root = findRoot();
  if (!root) return { ok: false, message: 'Solving/main.cpp not found in the open folder.' };

  const mainPath = path.join(root, ...MAIN);
  const templatePath = path.join(root, ...TEMPLATE);
  if (!fs.existsSync(templatePath)) {
    return { ok: false, message: 'Templates/template.cpp not found. Nothing was changed.' };
  }

  const fileName = name.replace(/ /g, '_') + '.cpp';
  const dstPath = path.join(root, 'Solving', fileName);
  if (fs.existsSync(dstPath)) {
    return { ok: false, message: `Solving/${fileName} already exists. Nothing was changed.` };
  }

  // Make sure unsaved edits in main.cpp end up in the copy.
  const openDoc = vscode.workspace.textDocuments.find(
    (d) => d.uri.scheme === 'file' && samePath(d.uri.fsPath, mainPath)
  );
  if (openDoc && openDoc.isDirty) {
    await openDoc.save();
  }

  try {
    fs.copyFileSync(mainPath, dstPath, fs.constants.COPYFILE_EXCL);
    fs.copyFileSync(templatePath, mainPath);
  } catch (e) {
    return { ok: false, message: `Failed: ${e.message}` };
  }

  // Put focus back on the Source Control box only via the message itself;
  // the sidebar stays where it is.
  const msg = `Finished "${name}" on `;
  const inScm = await setCommitMessage(root, msg);
  if (!inScm) await vscode.env.clipboard.writeText(msg);
    // Open the new file and switch to it. A failure here shouldn't undo the copy.
  try {
    const doc = await vscode.workspace.openTextDocument(vscode.Uri.file(dstPath));
    await vscode.window.showTextDocument(doc, { preview: false });
  } catch (e) {
    // ignore: the file was still created
  }
  await vscode.commands.executeCommand('workbench.view.explorer');

  return {
    ok: true,
    message:
      `Created Solving/${fileName} and reset main.cpp.` +
      (inScm
        ? ' Commit message is in Source Control.'
        : ' Could not reach Source Control, so the commit message is on your clipboard.'),
  };
}

async function newSolutionCommand() {
  const input = await vscode.window.showInputBox({
    prompt: 'Problem name',
    placeHolder: 'Name of the Problem',
    validateInput: (v) => {
      const n = clean(v);
      if (!n) return 'Enter a name';
      if (BAD_CHARS.test(n)) return 'Name contains characters not allowed in file names';
      return undefined;
    },
  });
  if (input === undefined) return; // cancelled

  const r = await createSolution(input);
  if (r.ok) {
    vscode.window.showInformationMessage(r.message);
  } else {
    vscode.window.showErrorMessage(r.message);
  }
}

function panelHtml(nonce, cspSource) {
  return `<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; style-src ${cspSource} 'nonce-${nonce}'; script-src 'nonce-${nonce}';">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<style nonce="${nonce}">
  body { padding: 8px 12px; }
  label { display: block; margin-bottom: 4px; }
  input {
    width: 100%; box-sizing: border-box; padding: 4px 6px;
    color: var(--vscode-input-foreground);
    background: var(--vscode-input-background);
    border: 1px solid var(--vscode-input-border, transparent);
    font-family: var(--vscode-font-family); font-size: var(--vscode-font-size);
  }
  input:focus { outline: 1px solid var(--vscode-focusBorder); outline-offset: -1px; }
  button {
    width: 100%; margin-top: 8px; padding: 5px; border: none; cursor: pointer;
    color: var(--vscode-button-foreground);
    background: var(--vscode-button-background);
    font-family: var(--vscode-font-family); font-size: var(--vscode-font-size);
  }
  button:hover:not(:disabled) { background: var(--vscode-button-hoverBackground); }
  button:disabled { opacity: 0.5; cursor: default; }
  #preview { margin-top: 8px; opacity: 0.75; word-break: break-all; }
  #status { margin-top: 8px; }
  .error { color: var(--vscode-errorForeground); }
</style>
</head>
<body>
  <label for="name">Problem name</label>
  <input id="name" type="text" placeholder="Name of the Problem" autocomplete="off" spellcheck="false">
  <div id="preview"></div>
  <button id="go" disabled>Create solution</button>
  <div id="status"></div>
<script nonce="${nonce}">
  const vscode = acquireVsCodeApi();
  const input = document.getElementById('name');
  const btn = document.getElementById('go');
  const preview = document.getElementById('preview');
  const status = document.getElementById('status');
  const clean = (s) => s.replace(/[\\\\/:*?"<>|;]/g, '').replace(/[,._\\-]/g, ' ').replace(/\\s+/g, ' ').trim().toLowerCase();

  function update() {
    const n = clean(input.value);
    btn.disabled = !n;
    preview.textContent = n ? 'Solving/' + n.replace(/ /g, '_') + '.cpp' : '';
  }
  function submit() {
    if (!clean(input.value)) return;
    btn.disabled = true;
    vscode.postMessage({ type: 'create', name: input.value });
  }

  input.addEventListener('input', () => { status.textContent = ''; update(); });
  input.addEventListener('keydown', (e) => { if (e.key === 'Enter') submit(); });
  btn.addEventListener('click', submit);
  window.addEventListener('message', (e) => {
    const m = e.data;
    if (m.type !== 'result') return;
    status.textContent = m.message;
    status.className = m.ok ? '' : 'error';
    if (m.ok) input.value = '';
    update();
    input.focus();
  });
  update();
</script>
</body>
</html>`;
}

class PanelProvider {
  resolveWebviewView(view) {
    view.webview.options = { enableScripts: true };
    const nonce = crypto.randomBytes(16).toString('hex');
    view.webview.html = panelHtml(nonce, view.webview.cspSource);
    view.webview.onDidReceiveMessage(async (m) => {
      if (m && m.type === 'create') {
        const r = await createSolution(String(m.name || ''));
        view.webview.postMessage({ type: 'result', ...r });
        if (r.ok) vscode.window.showInformationMessage(r.message);
      }
    });
  }
}

function activate(context) {
  vscode.commands.executeCommand('setContext', 'cpSolutions.active', true);
  context.subscriptions.push(
    vscode.commands.registerCommand('cpSolutions.newSolution', newSolutionCommand),
    vscode.window.registerWebviewViewProvider('cpSolutions.panel', new PanelProvider())
  );
}

function deactivate() {}

module.exports = { activate, deactivate, _test: { createSolution, panelHtml } };
