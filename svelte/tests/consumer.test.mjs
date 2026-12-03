import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { pathToFileURL, fileURLToPath } from 'node:url';
import { test } from 'node:test';
import { Window } from 'happy-dom';
import { svelte } from '@sveltejs/vite-plugin-svelte';
import { build } from 'vite';

const root = fileURLToPath(new URL('../', import.meta.url));

test('every legacy tag compiles in a Svelte client consumer', async () => {
  const tags = JSON.parse(await readFile(new URL('legacy-tags.json', import.meta.url), 'utf8'));
  const fixture = await readFile(new URL('fixtures/AllTags.svelte', import.meta.url), 'utf8');
  const used = Array.from(fixture.matchAll(/^<(\w+)\s*\/>/gm), (match) => match[1]).sort();
  assert.deepEqual(used, tags);
  await build({
    root,
    configFile: false,
    cacheDir: 'build/vite-all-tags-cache',
    logLevel: 'silent',
    plugins: [svelte()],
    build: {
      outDir: 'build/all-tags',
      emptyOutDir: true,
      lib: {entry: 'tests/fixtures/all-tags.js', formats: ['es'], fileName: () => 'all-tags.js'},
      minify: false
    }
  });
  const result = await readFile(new URL('../build/all-tags/all-tags.js', import.meta.url), 'utf8');
  assert.ok(result.length > 0);
});

test('a Svelte consumer builds the packaged entry and responds to local input', async () => {
  await build({
    root,
    configFile: false,
    cacheDir: 'build/vite-consumer-cache',
    logLevel: 'silent',
    plugins: [svelte()],
    build: {
      outDir: 'build/consumer',
      emptyOutDir: true,
      lib: {entry: 'tests/fixtures/consumer.js', formats: ['es'], fileName: () => 'consumer.js'},
      minify: false
    }
  });

  const css = await readFile(new URL('../build/consumer/lvui-svelte.css', import.meta.url), 'utf8');
  assert.match(css, /--lvui-theme-colors-accent-blue-default/);
  const dom = new Window({url: 'http://localhost/'});
  for (const name of ['window', 'document', 'navigator', 'customElements', 'HTMLElement', 'HTMLMediaElement', 'Element', 'Node', 'Text', 'Comment', 'Document', 'ShadowRoot', 'Event', 'CustomEvent', 'MouseEvent', 'MutationObserver']) {
    Object.defineProperty(globalThis, name, {value: name === 'window' ? dom : dom[name], configurable: true, writable: true});
  }
  globalThis.getComputedStyle = dom.getComputedStyle.bind(dom);
  globalThis.requestAnimationFrame = dom.requestAnimationFrame.bind(dom);
  globalThis.cancelAnimationFrame = dom.cancelAnimationFrame.bind(dom);
  const consumer = await import(pathToFileURL(`${root}build/consumer/consumer.js`));
  const host = document.createElement('div');
  document.body.append(host);
  const instance = consumer.attach(host);
  consumer.flushSync();

  const field = host.querySelector('input[type="text"]');
  field.value = 'Project';
  field.dispatchEvent(new dom.Event('input', {bubbles: true}));
  consumer.flushSync();
  assert.equal(host.querySelector('[data-testid="state"]').textContent, 'Project:no');

  const upload = host.querySelector('input[type="file"]');
  const transfer = new dom.DataTransfer();
  transfer.items.add(new dom.File(['{}'], 'activity.json', {type: 'application/json'}));
  upload.files = transfer.files;
  upload.dispatchEvent(new dom.Event('input', {bubbles: true}));
  upload.dispatchEvent(new dom.Event('change', {bubbles: true}));
  consumer.flushSync();
  assert.equal(host.querySelector('[data-testid="selected-file"]').textContent, 'activity.json');
  assert.equal(upload.files[0].name, 'activity.json');

  host.querySelector('input[type="checkbox"]').click();
  consumer.flushSync();
  assert.equal(host.querySelector('[data-testid="state"]').textContent, 'Project:yes');

  const open = [...host.querySelectorAll('button')].find((button) => button.textContent.trim() === 'Open');
  const tooltipId = open.getAttribute('aria-describedby');
  assert.ok(tooltipId);
  assert.equal(host.querySelector(`[id="${tooltipId}"]`).textContent, 'Open confirmation');
  open.click();
  consumer.flushSync();
  assert.equal(host.querySelector('[data-testid="dialog-state"]').textContent, 'open');
  assert.equal(host.querySelector('dialog').open, true);
  host.querySelector('button[aria-label="Close dialog"]').click();
  consumer.flushSync();
  assert.equal(host.querySelector('[data-testid="dialog-state"]').textContent, 'closed');
  assert.equal(host.querySelector('dialog').open, false);
  open.click();
  consumer.flushSync();
  assert.equal(host.querySelector('dialog').open, true);

  assert.match(host.textContent, /Child/);
  host.querySelector('button[aria-label="Collapse Root"]').click();
  consumer.flushSync();
  assert.doesNotMatch(host.textContent, /Child/);
  host.querySelector('button[aria-label="Expand Root"]').click();
  consumer.flushSync();
  assert.match(host.textContent, /Child/);

  const menu = host.querySelector('[role="menu"]');
  menu.focus();
  menu.dispatchEvent(new dom.KeyboardEvent('keydown', {key: 'ArrowUp', bubbles: true}));
  assert.equal(document.activeElement.textContent.trim(), 'Last');
  menu.dispatchEvent(new dom.KeyboardEvent('keydown', {key: 'Escape', bubbles: true}));
  consumer.flushSync();
  assert.equal(host.querySelector('[role="menu"]'), null);
  await consumer.unmount(instance);
  await dom.happyDOM.close();
});
