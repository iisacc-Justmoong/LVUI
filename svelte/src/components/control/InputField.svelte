<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import Icon from './Icon.svelte';
  export let text = '';
  export let label = '';
  export let placeholderText = '';
  export let mode: 'default' | 'search' = 'default';
  export let type = 'text';
  export let name = '';
  export let readOnly = false;
  export let disabled = false;
  export let required = false;
  export let clearButtonVisible = true;
  export let hint = '';
  const dispatch = createEventDispatcher<{textEdited: string; input: Event; change: Event}>();
</script>
<label class="lvui-field" data-disabled={disabled}>
  {#if label}<span class="lvui-field__label">{label}</span>{/if}
  <span class="lvui-input-wrap">
    {#if mode === 'search'}<Icon name="searchField" size={12} />{/if}
    {#if type === 'file'}
      <!-- The browser owns the selected files. Assigning a nonempty value is forbidden. -->
      <input {...$$restProps} type="file" {name} {required} {disabled}
        aria-label={label || $$restProps['aria-label'] || 'File'} on:input on:change />
    {:else}
      <input {...$$restProps} {type} {name} {required} {disabled} readonly={readOnly} value={text}
        aria-label={label || $$restProps['aria-label'] || placeholderText || 'Text'} placeholder={placeholderText}
        on:input={(event) => { text = event.currentTarget.value; dispatch('textEdited', text); dispatch('input', event); }} on:change />
      {#if clearButtonVisible && text && !disabled && !readOnly}<button type="button" class="lvui-field__clear" aria-label="Clear text" on:click={() => {text = ''; dispatch('textEdited', text);}}>×</button>{/if}
    {/if}
  </span>
  {#if hint}<span class="lvui-field__hint">{hint}</span>{/if}
</label>
