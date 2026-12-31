import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import { after, before, test } from 'node:test';
import { svelte } from '@sveltejs/vite-plugin-svelte';
import { createServer } from 'vite';

const root = fileURLToPath(new URL('../', import.meta.url));
const tags = JSON.parse(await readFile(new URL('legacy-tags.json', import.meta.url), 'utf8'));
let server;
let library;
let render;

before(async () => {
  server = await createServer({
    root,
    configFile: false,
    cacheDir: 'build/vite-cache',
    logLevel: 'silent',
    plugins: [svelte()],
    server: { middlewareMode: true },
    appType: 'custom'
  });
  library = await server.ssrLoadModule('/build/package/index.js');
  ({ render } = await server.ssrLoadModule('svelte/server'));
});
after(async () => { await server?.close(); });

test('all legacy component tags import and render on the server', () => {
  assert.deepEqual(Object.keys(library).sort(), tags);
  for (const name of tags) {
    assert.equal(typeof library[name], 'function', name);
    assert.doesNotThrow(() => render(library[name]), name);
  }
});

test('representative controls render caller-provided content and native states', () => {
  const button = render(library.PushButton, {props: {text: 'Save project', disabled: true}}).body;
  assert.match(button, /Save project/);
  assert.match(button, /<button[^>]*disabled/);
  const field = render(library.InputField, {props: {label: 'Name', text: 'Example', required: true}}).body;
  assert.match(field, /Name/);
  assert.match(field, /value="Example"/);
  assert.match(field, /required/);
  const check = render(library.CheckBox, {props: {text: 'Active', checked: true}}).body;
  assert.match(check, /type="checkbox"[^>]*checked/);
  const modal = render(library.Modal, {props: {title: 'Confirm', open: true}}).body;
  assert.match(modal, /<dialog[^>]*open/);
  assert.match(modal, /Confirm/);
  const menu = render(library.ContextMenu, {props: {open: true, items: [{label: 'Rename'}]}}).body;
  assert.match(menu, /role="menu"/);
  assert.match(menu, /Rename/);
});

test('file input preserves browser-owned selection rather than writing a file path', () => {
  const field = render(library.InputField, {props: {type: 'file', name: 'activityFile', label: 'Activity JSON', text: 'untrusted-path.json', accept: '.json', required: true}}).body;
  const input = field.match(/<input[^>]+>/)?.[0];
  assert.ok(input);
  assert.match(input, /type="file"/);
  assert.match(input, /name="activityFile"/);
  assert.match(input, /accept="\.json"/);
  assert.match(input, /required/);
  assert.doesNotMatch(input, /\svalue=/);
});

test('controls expose the LVUI default visual structures without losing native semantics', async () => {
  const button = render(library.PushButton, {props: {text: 'Button'}}).body;
  const labelButton = render(library.LabelButton, {props: {text: 'Button'}}).body;
  assert.match(button, /data-tone="default"/);
  assert.match(labelButton, /data-tone="default"/);

  const pickerButton = render(library.ColorPickerButton, {props: {label: 'Color'}}).body;
  assert.match(pickerButton, /class="lvui-color-picker-button/);
  assert.match(pickerButton, /type="color"/);

  const stepper = render(library.Stepper, {props: {value: 5, label: 'Quantity'}}).body;
  assert.match(stepper, /aria-label="Decrease Quantity"/);
  assert.match(stepper, /aria-label="Increase Quantity"/);
  assert.doesNotMatch(stepper, /type="number"/);

  const combo = render(library.ComboBox, {props: {label: 'Choice', items: ['First']}}).body;
  assert.match(combo, /class="lvui-combobox/);
  assert.match(combo, /<select/);

  const styles = await readFile(new URL('../build/package/styles.css', import.meta.url), 'utf8');
  const popover = styles.match(/\.lvui-popover__panel\s*\{([^}]+)\}/)?.[1] ?? '';
  const accent = styles.match(/\.lvui-popover__panel::before\s*\{([^}]+)\}/)?.[1] ?? '';
  assert.match(popover, /background: var\(--lvui-color-surface-solid\)/);
  assert.doesNotMatch(popover, /opacity:/);
  assert.match(accent, /opacity: \.15;/);
  assert.match(accent, /pointer-events: none/);
  assert.equal(accent.match(/radial-gradient\(/g)?.length, 8);
  const panel = styles.match(/\.lvui-dialog\[data-alert\]\s*\{([^}]+)\}/)?.[1] ?? '';
  assert.match(panel, /width: min\(var\(--lvui-theme-metrics-size-256\)/);
  assert.match(panel, /max-height: calc\(100dvh - 2 \* var\(--lvui-theme-metrics-space-24\)\)/);
  assert.match(panel, /overflow: auto/);
  const alert = render(library.Alert, {props: {open: true, title: 'Title', message: 'Description', appIconSource: '/app.png'}}).body;
  assert.match(alert, /data-alert/);
  assert.match(alert, /lvui-alert__icon/);
  assert.ok(alert.includes('/app.png'));
  const custom = render(library.Alert, {props: {open: true, image: '/custom.png', appIconSource: '/app.png'}}).body;
  assert.ok(custom.includes('/custom.png') && !custom.includes('/app.png'));
  for (const props of [{}, {showIcon: false, image: '/off.png'}, {image: '', appIconSource: '/app.png'}])
    assert.doesNotMatch(render(library.Alert, {props: {open: true, ...props}}).body, /lvui-alert__icon/);
  assert.match(alert, /lvui-alert__actions/);
  assert.doesNotMatch(alert, /data-three=/);
  const threeActions = render(library.Alert, {props: {open: true, tertiaryText: 'Discard'}}).body;
  assert.match(threeActions, /data-three="true"/);
});

test('file and content cards use the LVUI preview and icon-tile layouts', () => {
  const file = render(library.Card, {props: {type: 'file', size: 'small', title: 'Image', metadata: 'PNG', previewSource: '/image.png'}}).body;
  assert.match(file, /class="lvui-card__preview"/);
  assert.match(file, /lvui-card__scrim/);
  assert.match(file, /lvui-card__caption/);
  assert.match(file, /Image/);
  const folder = render(library.Card, {props: {type: 'folder', title: 'Folder', statusText: 'Shared'}}).body;
  assert.match(folder, /lvui-card__icon-tile/);
  assert.match(folder, /lvui-card__header/);
  assert.match(folder, /Shared/);
});
