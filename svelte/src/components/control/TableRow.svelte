<script lang="ts">
	import TableCellItem from './TableCellItem.svelte';

	export let cellItems: any[] | undefined = undefined;
	export let cells: any[] = ['Text', 'Text', 'Text'];
	export let cellWidth = 0;
	export let cellHeight = 24;
	export let contentSpacing = 8;
	export let dividerColor = 'var(--lvui-color-panel-bg03)';
	export let textColor = 'var(--lvui-color-text-body)';

	$: source = cellItems ?? cells;
	$: normalized = (source ?? []).map((entry) =>
		typeof entry === 'string' || typeof entry === 'number' ? { text: String(entry) } : entry
	);
</script>

<div class="lvui-table-row" role="row" style={`--lvui-row-cell-w:${cellWidth > 0 ? `${cellWidth}px` : '0px'}; --lvui-row-cell-h:${cellHeight}px;`}>
	{#if normalized.length === 0}
		<TableCellItem text="Text" {cellHeight} {contentSpacing} {dividerColor} {textColor} />
	{:else}
		{#each normalized as entry, idx (idx)}
			<TableCellItem itemData={entry} text={String(entry?.text ?? entry?.label ?? 'Text')} {cellHeight} {contentSpacing} {dividerColor} {textColor} />
		{/each}
	{/if}
</div>

<style>
	.lvui-table-row {
		display: grid;
		grid-auto-flow: column;
		grid-auto-columns: minmax(var(--lvui-row-cell-w, 234px), 1fr);
		align-items: stretch;
	}
</style>
