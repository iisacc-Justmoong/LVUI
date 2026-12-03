<script lang="ts">
  import Icon from '../control/Icon.svelte';
  export let label = '';
  export let detail = '';
  export let iconName = '';
  export let selected = false;
  export let showChevron = false;
  export let disabled = false;
</script>
<button {...$$restProps} type="button" class="lvui-list-item" aria-pressed={selected} {disabled} on:click>
  <span class="lvui-motion-visual">{#if iconName}<Icon name={iconName} />{/if}<span class="label">{label}</span>{#if detail}<span class="detail">{detail}</span>{/if}{#if showChevron}<span aria-hidden="true">›</span>{/if}<slot /></span>
</button>
<style>.lvui-list-item{display:block;border:0;padding:0;width:100%;text-align:left;color:var(--lvui-color-text-body);font:500 13px/13px var(--lvui-font-body);background:transparent;cursor:pointer}.lvui-list-item>.lvui-motion-visual{display:flex;align-items:center;gap:1px;min-height:22px;padding:2px 4px}.lvui-list-item:hover>.lvui-motion-visual{background:var(--lvui-theme-colors-panel-surface-alt)}.lvui-list-item[aria-pressed='true']>.lvui-motion-visual{background:var(--lvui-color-overlay-primary)}.lvui-list-item:focus-visible{outline:1.5px solid var(--lvui-color-primary);outline-offset:1px}.lvui-list-item:disabled{opacity:.35;cursor:default}.label{flex:1}.detail{font-size:11px;color:var(--lvui-color-text-description)}</style>
