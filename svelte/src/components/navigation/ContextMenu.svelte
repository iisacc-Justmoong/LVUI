<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import ContextMenuItem from './ContextMenuItem.svelte';

  // The owner supplies menu content and position; this component only keeps its visible state.
  export let open = false;
  export let x = 0;
  export let y = 0;
  export let items: Array<{id?: string; type?: string; divider?: boolean; label?: string; text?: string; title?: string; disabled?: boolean; enabled?: boolean; shortcut?: string; iconName?: string}> = [];
  export let label = 'Context menu';
  export let itemWidth = 161;
  export let autoCloseOnTrigger = true;
  const dispatch = createEventDispatcher<{itemTriggered: {index: number; item: unknown}; closed: void}>();

  function close() {
    open = false;
    dispatch('closed');
  }

  // Keyboard navigation is confined to the menu element and never reads application state.
  function keyboard(event: KeyboardEvent) {
    if (event.key === 'Escape') { event.preventDefault(); close(); return; }
    if (!['ArrowDown', 'ArrowUp', 'Home', 'End'].includes(event.key)) return;
    const menu = event.currentTarget as HTMLElement;
    const buttons = Array.from(menu.querySelectorAll<HTMLButtonElement>('button:not(:disabled)'));
    if (!buttons.length) return;
    event.preventDefault();
    const current = buttons.findIndex((button) => button.matches(':focus'));
    const next = event.key === 'Home' ? 0 : event.key === 'End' ? buttons.length - 1 :
      current < 0 ? (event.key === 'ArrowUp' ? buttons.length - 1 : 0) :
      (current + (event.key === 'ArrowUp' ? -1 : 1) + buttons.length) % buttons.length;
    buttons[next]?.focus();
  }
</script>

{#if open}
  <div {...$$restProps} class="lvui-menu lvui-material" role="menu" aria-label={label} tabindex="-1" style={`left:${x}px;top:${y}px;width:${itemWidth}px;`} on:keydown={keyboard}>
    {#each items as item, index (item.id ?? index)}
      {#if item.divider || item.type === 'divider'}
        <div class="lvui-menu-divider" role="separator"></div>
      {:else}
        <ContextMenuItem label={item.label ?? item.text ?? item.title ?? ''} disabled={item.disabled || item.enabled === false} key={item.shortcut ?? ''} iconName={item.iconName ?? ''} on:trigger={() => { dispatch('itemTriggered', {index, item}); if (autoCloseOnTrigger) close(); }} />
      {/if}
    {/each}
    <slot />
  </div>
{/if}
