<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import Modal from './Modal.svelte';
  import AlertButton from './AlertButton.svelte';
  export let open = false;
  export let title = 'Alert';
  export let message = '';
  export let primaryText = 'Continue';
  export let secondaryText = 'Cancel';
  export let tertiaryText = '';
  export let primaryEnabled = true;
  export let showIcon = true;
  // The caller can supply an image URL or the app's shared icon. An explicit
  // empty URL suppresses the document fallback, including during SSR.
  export let image: string | undefined = undefined;
  export let imageSource: string | undefined = undefined;
  export let iconSource: string | undefined = undefined;
  export let appIconSource: string | undefined = undefined;
  let documentIcon = '';
  let failedSource = '';
  $: source = image ?? imageSource ?? iconSource ?? appIconSource ?? documentIcon;

  // Read the owning document only when mounted. Embedded apps can provide
  // their own appIconSource without consulting an outer window.
  function readAppIcon(node: HTMLElement) {
    const doc = node.ownerDocument;
    documentIcon = doc.querySelector<HTMLLinkElement>('link[rel~="apple-touch-icon"][href]')?.href
      ?? doc.querySelector<HTMLLinkElement>('link[rel~="icon"][href]')?.href ?? '';
  }
  const dispatch = createEventDispatcher<{primaryClicked: void; secondaryClicked: void; tertiaryClicked: void; dismissed: void}>();
</script>
<Modal {...$$restProps} bind:open {title} alert dismissOnBackground={false} closeButton={false} role="alertdialog" on:closed={() => dispatch('dismissed')}>
  <div class="lvui-alert__content" use:readAppIcon>
    {#if showIcon && source && source !== failedSource}
      {#key source}
        <img class="lvui-alert__icon" src={source} alt="" aria-hidden="true"
          on:error={(event) => { failedSource = event.currentTarget.getAttribute('src') ?? ''; }} />
      {/key}
    {/if}
    <div class="lvui-alert__copy"><h2>{title}</h2>{#if message}<p>{message}</p>{/if}</div>
    <slot />
  </div>
  <div class="lvui-alert__actions" data-three={tertiaryText ? 'true' : undefined} slot="actions">
    {#if tertiaryText}<AlertButton text={primaryText} tone="primary" disabled={!primaryEnabled} on:click={() => dispatch('primaryClicked')} /><AlertButton text={tertiaryText} tone="destructive" on:click={() => dispatch('tertiaryClicked')} />{/if}
    {#if secondaryText}<AlertButton text={secondaryText} tone="default" on:click={() => {open = false; dispatch('secondaryClicked');}} />{/if}
    {#if !tertiaryText}<AlertButton text={primaryText} tone="primary" disabled={!primaryEnabled} on:click={() => dispatch('primaryClicked')} />{/if}
  </div>
</Modal>
