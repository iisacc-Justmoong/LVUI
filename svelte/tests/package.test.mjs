import assert from 'node:assert/strict';
import { execFile } from 'node:child_process';
import { readFile } from 'node:fs/promises';
import { dirname, join } from 'node:path';
import { promisify } from 'node:util';
import { test } from 'node:test';

const exec = promisify(execFile);
const root = new URL('../', import.meta.url);

test('the distributable contains each component, generated CSS, types and license', async () => {
  const args = ['pack', '--dry-run', '--ignore-scripts', '--json'];
  const npmCli = process.env.npm_execpath ?? (process.platform === 'win32'
    ? join(dirname(process.execPath), 'node_modules', 'npm', 'bin', 'npm-cli.js') : null);
  const {stdout} = npmCli
    ? await exec(process.execPath, [npmCli, ...args], {cwd: root})
    : await exec('npm', args, {cwd: root});
  const [archive] = JSON.parse(stdout);
  const paths = new Set(archive.files.map((file) => file.path));
  const tags = JSON.parse(await readFile(new URL('legacy-tags.json', import.meta.url), 'utf8'));
  for (const name of tags) {
    assert.ok([...paths].some((path) => path.endsWith(`/components/control/${name}.svelte`) ||
      path.endsWith(`/components/navigation/${name}.svelte`) || path.endsWith(`/components/surfaces/${name}.svelte`) ||
      path.endsWith(`/components/theme/${name}.svelte`)), name);
  }
  for (const path of ['LICENSE', 'NOTICE.md', 'AGENTS.md', 'docs/Contract.md', 'docs/Contract.agent.json',
    'docs/agent-index.json', 'docs/agent-document.schema.json', 'build/package/index.js', 'build/package/index.d.ts',
    'build/package/styles.css', 'build/package/theme.css', 'build/package/color-default.js',
    'build/package/design-assets/checkbox-checked.svg', 'build/package/design-assets/tooltip-body.svg',
    'build/package/design-assets/color-hue-spectrum.png', 'build/package/design-assets/color-saturation-triangle.svg',
    'build/package/design-assets/alert-adjustments.svg', 'build/package/design-assets/sheet-close.svg',
    'build/package/design-assets/stepper-updown-primary.svg', 'build/package/design-assets/icons/nodesfolder.svg',
    'build/package/design-assets/LVRS-MIT.txt']) {
    assert.ok(paths.has(path), path);
  }
});
