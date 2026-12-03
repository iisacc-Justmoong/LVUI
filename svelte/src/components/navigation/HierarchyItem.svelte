<script lang="ts">
	import { createEventDispatcher } from 'svelte';
	import Label from '../control/Label.svelte';
  import Icon from '../control/Icon.svelte';

	export let itemId: number | string = -1;
	export let itemKey = '';
	export let label = 'Label';
	export let iconName = '';
	export let iconSource = '';
	export let iconGlyph = '';
	export let showChevron = true;
	export let expanded = false;
	export let selected = false;
	export let indentLevel = 0;
	export let indentStep = 13;
	export let rowHeight = 24;
	export let iconSize = 18;
	export let disabled = false;

	const dispatch = createEventDispatcher<{ activate: void; toggle: void }>();

	$: leftPad = 8 + Math.max(0, indentLevel) * indentStep;
</script>

<div
	class="lvui-hierarchy-item {selected ? 'selected' : ''}"
	style={`--lvui-item-h:${rowHeight}px; --lvui-item-icon:${iconSize}px; --lvui-item-pad-left:${leftPad}px;`}
	data-item-id={String(itemId)}
	data-item-key={itemKey}
>
	<button type="button" class="main" disabled={disabled} aria-pressed={selected} on:click={() => dispatch('activate')}>
		<span class="icon-wrap lvui-motion-visual">
			{#if iconSource.length > 0}
				<img src={iconSource} alt={iconName || label} class="icon" />
			{:else}
				{#if iconGlyph}<span class="icon-glyph" aria-hidden="true">{iconGlyph}</span>{:else}<Icon name={iconName} size={iconSize} />{/if}
			{/if}
		</span>
		<Label variant="body" truncate={true}>{label}</Label>
	</button>
	{#if showChevron}
		<button type="button" class="chevron" disabled={disabled} aria-label={`${expanded ? 'Collapse' : 'Expand'} ${label}`} aria-expanded={expanded} on:click={() => dispatch('toggle')}>
			<Icon name={expanded ? 'generalchevronDown' : 'generalchevronRight'} size={16} />
		</button>
	{/if}
</div>

<style>
	.lvui-hierarchy-item {
		display: flex;
		width: 200px;
		max-width: 100%;
		align-items: center;
		min-height: var(--lvui-item-h, 28px);
		padding-left: var(--lvui-item-pad-left, 8px);
		padding-right: var(--lvui-gap-8, 8px);
		gap: var(--lvui-gap-6, 6px);
		box-sizing: border-box;
	}

	.main {
		flex: 1;
		min-width: 0;
		display: inline-flex;
		align-items: center;
		gap: var(--lvui-gap-6, 6px);
		border: 0;
		background: transparent;
		padding: 0;
		cursor: pointer;
		text-align: left;
	}

	.icon-wrap,
	.icon,
	.icon-glyph {
		width: var(--lvui-item-icon, 22px);
		height: var(--lvui-item-icon, 22px);
		display: inline-flex;
		align-items: center;
		justify-content: center;
	}

	.icon {
		object-fit: contain;
	}

	.chevron {
		border: 0;
		background: transparent;
		padding: 0;
		cursor: pointer;
		opacity: 0.8;
	}

	.selected {
		background: var(--lvui-color-overlay-primary);
	}
</style>
