<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import Modal from './Modal.svelte';
  import AlertButton from './AlertButton.svelte';
  import adjustments from '../../design-assets/alert-adjustments.svg';
  export let open = false;
  export let title = 'Alert';
  export let message = '';
  export let primaryText = 'Continue';
  export let secondaryText = 'Cancel';
  export let tertiaryText = '';
  export let primaryEnabled = true;
  export let showIcon = true;
  const dispatch = createEventDispatcher<{primaryClicked: void; secondaryClicked: void; tertiaryClicked: void; dismissed: void}>();
</script>
<Modal {...$$restProps} bind:open {title} alert dismissOnBackground={false} closeButton={false} role="alertdialog" on:closed={() => dispatch('dismissed')}>
  <div class="lvui-alert__content">
    {#if showIcon}<div class="lvui-alert__icon"><img src={adjustments} alt="" aria-hidden="true" /></div>{/if}
    <div class="lvui-alert__copy"><h2>{title}</h2>{#if message}<p>{message}</p>{/if}</div>
    <slot />
  </div>
  <div class="lvui-alert__actions" data-three={tertiaryText ? 'true' : undefined} slot="actions">
    {#if tertiaryText}<AlertButton text={primaryText} tone="primary" disabled={!primaryEnabled} on:click={() => dispatch('primaryClicked')} /><AlertButton text={tertiaryText} tone="destructive" on:click={() => dispatch('tertiaryClicked')} />{/if}
    {#if secondaryText}<AlertButton text={secondaryText} tone="default" on:click={() => {open = false; dispatch('secondaryClicked');}} />{/if}
    {#if !tertiaryText}<AlertButton text={primaryText} tone="primary" disabled={!primaryEnabled} on:click={() => dispatch('primaryClicked')} />{/if}
  </div>
</Modal>
