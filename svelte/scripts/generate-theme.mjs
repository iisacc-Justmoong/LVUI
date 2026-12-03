import { readFile, writeFile } from 'node:fs/promises';

// The native catalog is a build-time design source, not a consumer dependency.
const catalogUrl = new URL('../../catalog/lvui-style-tokens.json', import.meta.url);
const outputUrl = new URL('../src/theme.css', import.meta.url);
const colorOutputUrl = new URL('../src/color-default.js', import.meta.url);
const catalog = JSON.parse(await readFile(catalogUrl, 'utf8'));
const variables = new Map(catalog.variables.map((item) => [item.id, item]));
const modes = new Map(catalog.collections.map((item) => [item.id, item.defaultModeId]));
const number = (value) => String(Number(value.toFixed(6)));

function cssValue(variable) {
  const value = variable.valuesByMode[modes.get(variable.collectionId)];
  if (value?.type === 'VARIABLE_ALIAS') {
    const target = variables.get(value.id);
    if (!target) throw new Error(`Unknown token alias: ${value.id}`);
    return `var(${target.cssName})`;
  }
  if (variable.type === 'COLOR') {
    return `rgb(${number(value.r * 255)} ${number(value.g * 255)} ${number(value.b * 255)} / ${number(value.a)})`;
  }
  if (variable.type === 'STRING') return JSON.stringify(value);
  if (variable.type === 'FLOAT') {
    if (variable.scopes.includes('FONT_WEIGHT')) return number(value);
    if (variable.name.startsWith('Opacity/')) return number(value / 100);
    return `${number(value)}px`;
  }
  throw new Error(`Unsupported token: ${variable.name}`);
}

// Compatibility names used internally by the migrated component styles all resolve to LVUI tokens.
const aliases = {
  'color-panel-bg03': 'theme-colors-panel-window-alt',
  'color-panel-bg04': 'theme-colors-panel-sub-surface',
  'color-panel-bg05': 'theme-colors-panel-surface-solid',
  'color-panel-bg07': 'theme-colors-panel-surface-interactive',
  'color-panel-bg10': 'theme-colors-panel-surface-input',
  'color-panel-bg12': 'theme-colors-panel-surface-control',
  'color-surface-alt': 'theme-colors-panel-surface-alt',
  'color-surface-solid': 'theme-colors-panel-surface-solid',
  'color-surface-sub': 'theme-colors-panel-sub-surface',
  'color-context-divider': 'material-alert-divider',
  'color-text-primary': 'theme-colors-text-title-header-color',
  'color-text-body': 'theme-colors-text-body-color',
  'color-text-description': 'theme-colors-text-description-color',
  'color-text-caption': 'theme-colors-text-caption-color',
  'color-text-disabled': 'theme-colors-text-disabled-color',
  'color-primary': 'theme-colors-accent-blue-default',
  'color-danger': 'theme-colors-accent-red-default',
  'color-overlay-primary': 'theme-colors-accent-blue-overlay',
  'control-height-sm': 'theme-metrics-size-22',
  'radius-md': 'theme-metrics-radius-8',
  'gap-6': 'theme-metrics-space-6',
  'gap-8': 'theme-metrics-space-8'
};
for (const [short, name, weight] of [
  ['title', 'title', 'bold'], ['title2', 'subtitle', 'bold'],
  ['header', 'header', 'semi-bold'], ['header2', 'subheader', 'semi-bold'],
  ['body', 'body', 'medium'], ['description', 'description', 'semi-bold'],
  ['caption', 'caption', 'regular']
]) {
  aliases[`text-${short}-size`] = `theme-typography-${name}-text-${name}`;
  aliases[`text-${short}-line-height`] = `theme-typography-${name}-text-${name}-line-height`;
  aliases[`text-${short}-weight`] = `theme-typography-weight-${weight}`;
}
const names = new Set(catalog.variables.map((item) => item.cssName));
for (const target of Object.values(aliases)) {
  if (!names.has(`--lvui-${target}`)) throw new Error(`Missing LVUI token: ${target}`);
}
const lines = [
  '/* Generated from LVUI catalog/lvui-style-tokens.json. Do not edit. */',
  ':root {',
  ...catalog.variables.map((variable) => `  ${variable.cssName}: ${cssValue(variable)};`),
  ...Object.entries(aliases).map(([name, target]) => `  --lvui-${name}: var(--lvui-${target});`),
  '  --lvui-font-body: var(--lvui-theme-typography-font-font-body), sans-serif;',
  '}', ''
];
const result = lines.join('\n');
// A native color input needs a concrete #RRGGBB value instead of a CSS variable.
const blue = catalog.variables.find((item) => item.cssName === '--lvui-theme-colors-accent-blue-default');
if (!blue) throw new Error('Missing LVUI blue accent');
const blueColor = blue.valuesByMode[modes.get(blue.collectionId)];
const hex = [blueColor.r, blueColor.g, blueColor.b]
  .map((channel) => Math.round(channel * 255).toString(16).padStart(2, '0')).join('');
const colorResult = `// Generated from the LVUI blue accent token. Do not edit.\nexport const defaultColor = '#${hex}';\n`;
if (process.argv.includes('--check')) {
  for (const [url, expected] of [[outputUrl, result], [colorOutputUrl, colorResult]]) {
    if (await readFile(url, 'utf8').catch(() => '') !== expected) {
      throw new Error('Generated LVUI tokens are stale; run npm run tokens');
    }
  }
} else {
  await writeFile(outputUrl, result);
  await writeFile(colorOutputUrl, colorResult);
}
