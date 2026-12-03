<script lang="ts">
	import Label from './Label.svelte';
	import Icon from './Icon.svelte';

	export let cellItems: any[] | undefined = undefined;
	export let columns: any[] = ['Column', 'Column', 'Column'];
	export let rowHeight = 24;
	export let cellHorizontalPadding = 8;
	export let textColor = 'var(--lvui-color-text-description)';
	export let separatorHeight = 1;
	export let separatorColor = 'var(--lvui-color-panel-bg10)';

	$: source = cellItems ?? columns;
	$: normalized = (source ?? []).map((entry) =>
		typeof entry === 'string' || typeof entry === 'number'
			? { label: String(entry), contentSpacing: cellHorizontalPadding }
			: {
					label: String(entry?.label ?? entry?.text ?? entry?.title ?? 'Column'),
					contentSpacing: Number(entry?.contentSpacing ?? entry?.horizontalPadding ?? cellHorizontalPadding)
				}
	);
</script>

<div class="lvui-table-header" role="rowgroup" style={`--lvui-header-row-h:${rowHeight}px; --lvui-header-sep-h:${separatorHeight}px; --lvui-header-sep:${separatorColor};`}>
	<div class="row" role="row">
		{#each normalized as col, idx (idx)}
			<div class="cell" role="columnheader" style={`padding-left:${Math.max(0, col.contentSpacing)}px;`}>
				<Icon name="generalchevronDown" />
				<Label variant="description" color={textColor} truncate={true} block={true}>{col.label}</Label>
			</div>
		{/each}
	</div>
	<div class="separator"></div>
</div>

<style>
	.lvui-table-header {
		display: flex;
		flex-direction: column;
	}

	.row {
		display: grid;
		grid-auto-flow: column;
		grid-auto-columns: 1fr;
		min-height: var(--lvui-header-row-h, 24px);
	}

	.cell {
		display: flex;
		align-items: center;
		gap: 7px;
		overflow: hidden;
	}

	.separator {
		height: var(--lvui-header-sep-h, 1px);
		background: var(--lvui-header-sep, var(--lvui-color-panel-bg10));
	}
</style>
