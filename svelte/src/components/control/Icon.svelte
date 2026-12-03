<script lang="ts">
  import { icons } from '../../icons.js';
  import { lvuiIcons } from '../../lvui-icons.js';
  export let name = '';
  export let source = '';
  export let size = 18;
  export let label = '';
  $: src = source || lvuiIcons[name] || icons[name];
</script>
{#if src}<img {...$$restProps} class="lvui-icon" {src} alt={label} aria-hidden={label ? undefined : true} width={size} height={size} style={`width:${size}px;height:${size}px;object-fit:contain;flex:none;`} />{/if}
