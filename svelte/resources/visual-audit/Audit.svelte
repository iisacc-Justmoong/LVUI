<script>
  import * as ui from '../../src/index.js';
  import cardPreview from './card-preview.png';

  // A local-only fixture: specimens supply content and state without application services.
  const tree = [{ key: 'one', label: 'Project', iconName: 'generalprojectStructure', children: [{key:'two', label:'Document'}] }];
  const segments = [{text:'Button'}, {text:'Button'}, {text:'Button',disabled:true}];
  const options = ['First', 'Second', 'Third'];
  const specimens = [
    ['AbstractButton', {text:'Button'}],
    ['AbstractInputBar', {placeholderText:'Placeholder'}],
    ['CheckBox', {text:'Label',checked:true}],
    ['CodeEditor', {text:'const value = 1;',label:'Code'}],
    ['ColorPicker', {label:'Color',value:'#8453e5',recentColors:['#8453e5','#2880e5','#33b977','#edba33','#ec6565']}],
    ['ColorPickerButton', {label:'Color',value:'#8453e5'}],
    ['ComboBox', {label:'Select',items:options,value:'First'}],
    ['DropdownButton', {text:'Button'}],
    ['HelpButton', {}],
    ['Icon', {name:'generalprojectStructure',label:'Project'}],
    ['IconButton', {iconName:'generalprojectStructure'}],
    ['IconMenuButton', {}],
    ['IconSegmentedControl', {items:[{text:'Project',iconName:'generalprojectStructure'},{text:'Print',iconName:'generalprint'}]}],
    ['InputField', {placeholderText:'Placeholder'}],
    ['Label', {text:'Label',variant:'body'}],
    ['LabelButton', {text:'Button'}],
    ['LabelMenuButton', {text:'Button'}],
    ['LabelSegmentedControl', {items:segments}],
    ['ProgressBar', {value:55}],
    ['PushButton', {text:'Button',tone:'default'}],
    ['RadioButton', {text:'Label',group:'selected',value:'selected'}],
    ['Slider', {value:50,label:'Value'}],
    ['Stepper', {value:5}],
    ['Table', {}],
    ['TableCellItem', {text:'Text'}],
    ['TableHeader', {}],
    ['TableRow', {}],
    ['TextEditor', {text:'Text',label:'Description'}],
    ['ToggleSwitch', {text:'Label',checked:true}],
    ['ContextMenu', {}],
    ['ContextMenuDivider', {}],
    ['ContextMenuItem', {label:'Label',key:'⌘I',iconName:'generalprojectStructure'}],
    ['Hierarchy', {model:tree,minimumPanelHeight:140}],
    ['HierarchyItem', {label:'Label',iconName:'generalprojectStructure',expanded:true}],
    ['HierarchyList', {model:tree}],
    ['HierarchyToolbar', {buttonItems:[{text:'Project',iconName:'generalprojectStructure'},{text:'Print',iconName:'generalprint'}]}],
    ['Link', {href:'#Link'}, 'Link'],
    ['List', {items:['Label','Label','Label'],minimumListHeight:120}],
    ['ListFooter', {}],
    ['ListItem', {label:'Label',detail:'Detail',iconName:'generalprojectStructure'}],
    ['ListItemComposite', {label:'Label',expanded:true}, 'Child'],
    ['ListItemSelector', {label:'Label',selected:true}],
    ['ListToolbar', {icon1:'generalprojectStructure',icon2:'generalprint'}],
    ['Menu', {}, 'Menu'],
    ['MenuDivider', {}],
    ['MenuItem', {label:'Label',key:'⌘I',iconName:'generalprojectStructure'}],
    ['ToolbarButton', {iconName:'generalprojectStructure',text:'Project'}],
    ['Alert', {}],
    ['AlertButton', {text:'Continue'}],
    ['AppCard', {title:'Title',subtitle:'Description'}, 'Content'],
    ['Card', {title:'Coastal house.png',metadata:'PNG · 1536 × 1024',type:'file',size:'small',previewSource:cardPreview}],
    ['MaterialSurface', {material:'dense'}, 'Material'],
    ['Modal', {}],
    ['PanelMaterial', {material:'dense'}, 'Panel'],
    ['Popover', {text:'Options',open:true}, 'Popover content'],
    ['Sheet', {}],
    ['Tooltip', {text:'Tooltip'}, 'Trigger'],
    ['WindowMaterial', {material:'dense'}, 'Window'],
    ['LvrsThemeProvider', {}, 'Theme content']
  ];
  let active = '';
</script>

<svelte:head><title>LVUI-Svelte visual audit</title></svelte:head>
<header class="intro"><h1>LVUI-Svelte</h1><p>59 visual components · Figma LVUI comparison</p></header>
<main class="grid">
  {#each specimens as [name, props, child], index (name)}
    <section class="specimen" data-component={name}>
      <div class="heading"><span class="number">{String(index + 1).padStart(2,'0')}</span><h2>{name}</h2></div>
      <div class="stage">
        {#if name === 'Modal'}
          <button type="button" on:click={() => active = name}>Open modal</button>
          <ui.Modal title="Title" open={active === name} on:closed={() => active = ''}>Description</ui.Modal>
        {:else if name === 'Sheet'}
          <button type="button" on:click={() => active = name}>Open sheet</button>
          <ui.Sheet title="Title" open={active === name} on:closed={() => active = ''}>Description</ui.Sheet>
        {:else if name === 'Alert'}
          <button type="button" on:click={() => active = name}>Open alert</button>
          <ui.Alert title="Title" message="Description" open={active === name} on:dismissed={() => active = ''} />
        {:else if name === 'ContextMenu'}
          <button type="button" on:click={() => active = name}>Open context menu</button>
          <ui.ContextMenu open={active === name} x={200} y={100} items={[{label:'Label',shortcut:'⌘I'},{label:'Second'}]} on:closed={() => active = ''} />
        {:else if name === 'Tooltip'}
          <ui.Tooltip text="Tooltip"><button type="button">Focus tooltip</button></ui.Tooltip>
        {:else if child}
          <svelte:component this={ui[name]} {...props}>{child}</svelte:component>
        {:else}
          <svelte:component this={ui[name]} {...props} />
        {/if}
      </div>
    </section>
  {/each}
</main>

<style>
  .intro, .grid, .specimen, .heading, .stage { box-sizing: border-box; }
  :global(body) { margin: 0; background: var(--lvui-theme-colors-panel-canvas); color: var(--lvui-color-text-body); font-family: var(--lvui-font-body); }
  .intro { padding: 24px 28px 12px; }
  .intro h1 { font-size: 20px; margin: 0 0 6px; }
  .intro p { margin: 0; color: var(--lvui-color-text-description); font-size: 12px; }
  .grid { display: grid; grid-template-columns: repeat(3, minmax(0, 1fr)); gap: 12px; padding: 12px 28px 40px; }
  .specimen { min-width: 0; border: 1px solid var(--lvui-theme-colors-panel-surface-input); border-radius: 8px; background: var(--lvui-theme-colors-panel-window); }
  .heading { display: flex; align-items: center; gap: 8px; padding: 10px 12px; border-bottom: 1px solid var(--lvui-theme-colors-panel-surface-input); }
  .heading h2, .number { font-size: 11px; font-weight: 500; margin: 0; }
  .number { color: var(--lvui-color-text-caption); }
  .stage { min-height: 104px; display: flex; align-items: center; padding: 16px; }
  .stage > button { font: inherit; color: var(--lvui-color-text-body); background: var(--lvui-color-surface-solid); border: 0; border-radius: 6px; padding: 6px 10px; }
  @media (max-width: 900px) { .grid { grid-template-columns: repeat(2, minmax(0,1fr)); } }
  @media (max-width: 550px) { .grid { grid-template-columns: 1fr; padding: 12px; } }
</style>
