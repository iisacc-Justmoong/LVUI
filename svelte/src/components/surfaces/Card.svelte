<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import Icon from '../control/Icon.svelte';
  import ProgressBar from '../control/ProgressBar.svelte';
  export let title = '';
  export let description = '';
  export let metadata = '';
  export let statusText = '';
  export let type: 'file' | 'filePreview' | 'folder' | 'project' | 'device' | 'model' | 'member' | 'link' = 'file';
  export let size: 'small' | 'medium' | 'large' = 'medium';
  export let detail: 'brief' | 'detailed' = 'brief';
  export let selected = false;
  export let selectable = false;
  export let disabled = false;
  export let href: string | undefined = undefined;
  export let previewSource = '';
  export let previewAlt = '';
  export let iconName = '';
  export let iconSource = '';
  export let actionText = '';
  export let rows: Array<{label: string; value: string}> = [];
  export let progress = 0;
  export let progressLabel = 'Progress';
  export let loading: 'lazy' | 'eager' = 'lazy';
  let className = ''; export { className as class };
  const dispatch = createEventDispatcher<{click: MouseEvent; select: boolean}>();
  $: element = href !== undefined ? 'a' : selectable ? 'button' : 'article';
  $: fileCard = type === 'file' || type === 'filePreview';
  $: defaultIcon = ({folder: 'nodesfolder', project: 'generalprojectStructure', device: 'device', model: 'model', member: 'member', link: 'globe'} as Record<string, string>)[type] || '';
  function activate(event: MouseEvent) {
    if (disabled) {event.preventDefault(); return;}
    if (selectable) {selected = !selected; dispatch('select', selected);}
    dispatch('click', event);
  }
</script>
<svelte:element this={element} {...$$restProps} class="lvui-card {className}" {...{href: disabled ? undefined : href, type: element === 'button' ? 'button' : undefined, disabled: element === 'button' ? disabled : undefined}}
  aria-disabled={disabled || undefined} aria-pressed={element === 'button' ? selected : undefined}
  data-selected={selected} data-type={type} data-size={size} data-detail={detail} on:click={activate}>
  <div class="lvui-card__visual lvui-motion-visual">
    {#if fileCard}
      <slot name="preview">{#if previewSource}<img class="lvui-card__preview" src={previewSource} alt={previewAlt} {loading} decoding="async" />{/if}</slot>
      <div class="lvui-card__scrim" aria-hidden="true"></div>
      <div class="lvui-card__caption">
        {#if title}<h3>{title}</h3>{/if}
        {#if metadata}<span class="lvui-card__meta">{metadata}</span>{/if}
        {#if detail === 'detailed' && description}<p>{description}</p>{/if}
        <slot />
      </div>
    {:else}
      <div class="lvui-card__body">
        <div class="lvui-card__header">
          <div class="lvui-card__icon-tile"><slot name="icon"><Icon name={iconName || defaultIcon} source={iconSource} size={18} /></slot></div>
          {#if statusText}<span class="lvui-card__meta">{statusText}</span>{/if}
        </div>
        <div class="lvui-card__content">
          <div class="lvui-card__heading">
            {#if title}<h3>{title}</h3>{/if}
            {#if description}<p>{description}</p>{/if}
          </div>
          {#if rows.length}<dl class="lvui-card__rows">{#each rows as row}<div><dt>{row.label}</dt><dd>{row.value}</dd></div>{/each}</dl>{/if}
          {#if type === 'project' || type === 'device'}<ProgressBar value={progress} label={progressLabel} />{/if}
          <slot />
        </div>
        {#if metadata || actionText}<div class="lvui-card__footer"><span class="lvui-card__meta">{metadata}</span>{#if actionText}<span class="lvui-card__action">{actionText}</span>{/if}</div>{/if}
      </div>
    {/if}
  </div>
</svelte:element>
