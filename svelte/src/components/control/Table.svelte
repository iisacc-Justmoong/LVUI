<script lang="ts">
	import TableHeader from './TableHeader.svelte';
	import TableRow from './TableRow.svelte';

	export let headerCellItems: any[] | undefined = undefined;
	export let headerColumns: any[] = ['Column', 'Column', 'Column'];
	export let rows: any[] = [
		['Text', 'Text', 'Text'],
		['Text', 'Text', 'Text'],
		['Text', 'Text', 'Text']
	];
	export let rowHeight = 24;
	export let cellWidth = 0;
	export let backgroundColor = 'transparent';
	export let borderColor = 'var(--lvui-theme-colors-panel-surface-input)';
	export let borderWidth = 1;
	export let headerTextColor = 'var(--lvui-color-text-description)';
	export let cellTextColor = 'var(--lvui-color-text-body)';
	export let dividerColor = 'var(--lvui-color-panel-bg03)';
	export let headerSeparatorColor = 'var(--lvui-color-panel-bg10)';

	$: safeRows = Array.isArray(rows) ? rows : [];
</script>

<div class="lvui-table" role="table" aria-label="Data table" style={`--lvui-table-bg:${backgroundColor}; --lvui-table-border:${borderColor}; --lvui-table-border-w:${borderWidth}px;`}>
	<TableHeader cellItems={headerCellItems} columns={headerColumns} textColor={headerTextColor} separatorColor={headerSeparatorColor} rowHeight={rowHeight} />
	{#each safeRows as row, idx (idx)}
		<TableRow cellItems={Array.isArray(row) ? row : []} cellHeight={rowHeight} cellWidth={cellWidth} dividerColor={dividerColor} textColor={cellTextColor} />
	{/each}
</div>

<style>
	.lvui-table {
		display: flex;
		flex-direction: column;
		width: 528px;
		max-width: 100%;
		background: var(--lvui-table-bg, var(--lvui-color-panel-bg10));
		border: var(--lvui-table-border-w, 1px) solid var(--lvui-table-border, var(--lvui-color-surface-alt));
		overflow: hidden;
	}
</style>
