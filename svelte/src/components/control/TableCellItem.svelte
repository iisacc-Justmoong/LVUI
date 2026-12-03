<script lang="ts">
	import Label from './Label.svelte';

	export let itemData: any = null;
	export let text = 'Text';
	export let cellHeight = 24;
	export let contentSpacing = 8;
	export let dividerColor = 'var(--lvui-color-panel-bg03)';
	export let textColor = 'var(--lvui-color-text-body)';
	export let showDivider = true;
	export let textStyle: import('../../types.js').LabelVariant = 'body';

	$: resolvedText = itemData && typeof itemData === 'object'
		? String(itemData.label ?? itemData.text ?? itemData.title ?? text)
		: text;
</script>

<div class="lvui-table-cell" role="cell" style={`--lvui-cell-h:${cellHeight}px; --lvui-cell-gap:${contentSpacing}px; --lvui-cell-divider:${dividerColor};`}>
	{#if showDivider}
		<div class="divider"></div>
	{/if}
	<Label variant={textStyle} color={textColor} truncate={true} block={true}>{resolvedText}</Label>
</div>

<style>
	.lvui-table-cell {
		display: flex;
		align-items: center;
		min-height: var(--lvui-cell-h, 24px);
		padding-left: var(--lvui-cell-gap, 8px);
		box-sizing: border-box;
		gap: var(--lvui-cell-gap, 8px);
		overflow: hidden;
	}

	.divider {
		width: 1px;
		align-self: stretch;
		background: var(--lvui-cell-divider, var(--lvui-color-panel-bg03));
	}
</style>
