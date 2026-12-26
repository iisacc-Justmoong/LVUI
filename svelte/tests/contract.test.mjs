import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import test from 'node:test';

const root = new URL('../', import.meta.url);
const read = (path) => readFile(new URL(path, root), 'utf8');

test('public component tags match the LVRS-Svelte release exactly', async () => {
  const expected = JSON.parse(await read('tests/legacy-tags.json'));
  const categories = ['control', 'navigation', 'surfaces', 'theme'];
  const actual = [];
  for (const category of categories) {
    const source = await read(`src/components/${category}/index.js`);
    actual.push(...Array.from(source.matchAll(/export \{ default as (\w+) \}/g), (match) => match[1]));
  }
  assert.equal(new Set(actual).size, actual.length);
  assert.deepEqual(actual.sort(), expected);
  const entry = await read('src/index.js');
  for (const category of categories) assert.match(entry, new RegExp(`components/${category}/index\\.js`));
});

test('the package has no runtime dependency other than its Svelte peer', async () => {
  const manifest = JSON.parse(await read('package.json'));
  assert.deepEqual(manifest.dependencies ?? {}, {});
  assert.deepEqual(Object.keys(manifest.peerDependencies), ['svelte']);
  assert.deepEqual(Object.keys(manifest.exports).sort(), ['.', './package.json', './styles.css', './theme.css']);
});

test('the local-only package cannot be published accidentally', async () => {
  const manifest = JSON.parse(await read('package.json'));
  assert.equal(manifest.private, true);
  assert.equal(manifest.publishConfig, undefined);
});

test('theme CSS is derived from the LVUI catalog', async () => {
  const css = await read('src/theme.css');
  assert.match(css, /--lvui-theme-colors-accent-blue-default:/);
  assert.match(css, /--lvui-theme-typography-body-text-body:\s*13px/);
  assert.match(css, /--lvui-color-primary:\s*var\(--lvui-theme-colors-accent-blue-default\)/);
});

test('MenuItem leaves its parent visible at rest and retains interaction fills', async () => {
  const css = await read('src/styles.css');
  const background = (selector) => css.split(selector + ' {')[1]?.split('}')[0].match(/background:\s*([^;]+)/)?.[1];
  assert.equal(background('.lvui-menu-item'), 'transparent');
  assert.equal(background('.lvui-menu-item:where([data-selected], :disabled, :focus-visible)'), 'var(--lvui-color-surface-solid)');
  assert.equal(background('.lvui-menu-item:hover:not([data-context])'), 'var(--lvui-theme-colors-panel-surface-alt)');
  assert.equal(background('.lvui-menu-item:active:not([data-context])'), 'var(--lvui-theme-colors-accent-blue-selected)');
  assert.equal(background('.lvui-menu-item[data-context]'), 'transparent');
});
