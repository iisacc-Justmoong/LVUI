<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import PushButton from '../control/PushButton.svelte';
  import sheetClose from '../../design-assets/sheet-close.svg';

  export let open = false;
  export let title = '';
  export let dismissOnBackground = true;
  export let closeButton = true;
  export let sheet = false;
  export let alert = false;
  // This one-time attribute makes SSR visible; subsequent changes belong to the dialog action.
  const initiallyOpen = open;
  const dispatch = createEventDispatcher<{closed: void}>();

  // Only the owned dialog element is changed. The action releases no external resources.
  function synchronize(node: HTMLDialogElement, visible: boolean) {
    function update(value: boolean) {
      if (value && !node.matches(':modal')) {
        if (node.open) node.removeAttribute('open');
        node.showModal();
      } else if (!value && node.open) {
        node.close();
      }
    }
    update(visible);
    return { update };
  }

  function backdrop(event: MouseEvent) {
    const node = event.currentTarget as HTMLDialogElement;
    if (!dismissOnBackground || event.target !== node) return;
    const bounds = node.getBoundingClientRect();
    if (event.clientX < bounds.left || event.clientX > bounds.right || event.clientY < bounds.top || event.clientY > bounds.bottom) open = false;
  }
</script>
<dialog {...$$restProps} open={initiallyOpen} use:synchronize={open} class="lvui-dialog" data-sheet={sheet || undefined} data-alert={alert || undefined} aria-label={title || 'Dialog'}
  on:cancel={(event) => {event.preventDefault(); open = false;}}
  on:close={(event) => {if (!(event.currentTarget as HTMLDialogElement).open) {open = false; dispatch('closed');}}} on:click={backdrop}>
  {#if !alert}
    {#if sheet}<div class="lvui-sheet__grabber" aria-hidden="true"><span></span></div>{/if}
    <div class="lvui-dialog__header"><h2>{title}</h2>{#if closeButton}{#if sheet}<button class="lvui-sheet__close" type="button" aria-label="Close dialog" on:click={() => open = false}><img src={sheetClose} alt="" /></button>{:else}<PushButton text="×" tone="borderless" aria-label="Close dialog" on:click={() => open = false} />{/if}{/if}</div>
  {/if}
  <div class="lvui-dialog__content"><slot /></div>
  <slot name="actions" />
</dialog>
