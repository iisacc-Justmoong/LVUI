# LVUI-Svelte

LVUI-Svelte is a Svelte 5 visual component library using the LVUI design tokens.
It keeps the 59 component tag names exported by `lvrs-svelte@0.2.1`. Svelte and
the browser provide the component and HTML execution environment; native LVUI,
iiGUI, Qt, WebAssembly, application state management, and routing are not
dependencies of this package.

## Build and use

The package is private and intended for local use. Build and verify this source:

```sh
npm ci
npm run build
npm test
npm run check
npm pack --ignore-scripts --pack-destination build
```

Install the resulting `build/lvui-svelte-0.1.0.tgz` in the consumer project:

```sh
npm install /path/to/lvui-svelte-0.1.0.tgz
```

```svelte
<script>
  import { InputField, PanelMaterial, PushButton } from 'lvui-svelte';

  let name = $state('');
</script>

<PanelMaterial>
  <InputField label="Project name" bind:text={name} />
  <PushButton text="Create" onclick={() => console.log(name)} />
</PanelMaterial>
```

The package entry imports its stylesheet. A consumer can also import
`lvui-svelte/styles.css` explicitly. CSS, component sources, declarations,
and the generated LVUI tokens are included in the package.

## Component tags

- Controls: `AbstractButton`, `AbstractInputBar`, `CheckBox`, `CodeEditor`,
  `ColorPicker`, `ColorPickerButton`, `ComboBox`, `DropdownButton`, `HelpButton`,
  `Icon`, `IconButton`, `IconMenuButton`, `IconSegmentedControl`, `InputField`,
  `Label`, `LabelButton`, `LabelMenuButton`, `LabelSegmentedControl`, `ProgressBar`,
  `PushButton`, `RadioButton`, `Slider`, `Stepper`, `Table`, `TableCellItem`,
  `TableHeader`, `TableRow`, `TextEditor`, and `ToggleSwitch`.
- Lists and menus: `ContextMenu`, `ContextMenuDivider`, `ContextMenuItem`,
  `Hierarchy`, `HierarchyItem`, `HierarchyList`, `HierarchyToolbar`, `Link`,
  `List`, `ListFooter`, `ListItem`, `ListItemComposite`, `ListItemSelector`,
  `ListToolbar`, `Menu`, `MenuDivider`, `MenuItem`, and `ToolbarButton`.
- Surfaces: `Alert`, `AlertButton`, `AppCard`, `Card`, `MaterialSurface`, `Modal`,
  `PanelMaterial`, `Popover`, `Sheet`, `Tooltip`, and `WindowMaterial`.
- Compatibility container: `LvrsThemeProvider`. This retains the old tag name;
  it does not apply an arbitrary or global theme.

The compatibility promise covers tag names, not every legacy property, event,
theme API, or motion utility. Native HTML controls and local visual interaction
are used for forms and disclosure. See the [contract](docs/Contract.md) for the
scope and verification limits, and the [structured document index](docs/agent-index.json)
for agent-readable documentation.

The local-only [visual audit fixture](docs/VisualAudit.md) renders all 59 tags
and provides controls for opening overlays. Run it from this directory with
`node node_modules/vite/bin/vite.js --config resources/visual-audit/vite.config.js`.
The fixture is a development resource and is not part of the published package.

## Design source and license

`npm run tokens` regenerates `src/theme.css` and the native color input default
from the parent repository's LVUI token catalog. `npm run build` checks those
generated files before packaging. The distributed output does not need the
catalog. Web backdrop filters approximate native materials and have not been
verified for pixel-identical rendering across browsers.

Adapted component structures and SVG assets remain under AGPL-3.0-only; see
[LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).
