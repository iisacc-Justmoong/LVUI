<script lang="ts">
	import { createEventDispatcher } from 'svelte';
	import ListFooter from './ListFooter.svelte';
	import ListItem from './ListItem.svelte';
	import ListToolbar from './ListToolbar.svelte';

	export let items: any[] = ['Label', 'Label', 'Label'];
	export let selectedIndex = 1;
	export let interactive = true;
	export let toolbarVisible = false;
	export let toolbarIcon1 = '';
	export let toolbarIcon2 = '';
	export let toolbarIcon3 = '';
	export let footerVisible = true;
	export let footerButton1: any = { type: 'icon', iconName: 'addFile' };
	export let footerButton2: any = { type: 'icon', iconName: 'generaldelete' };
	export let footerButton3: any = { type: 'icon', iconName: 'settings' };
	export let listWidth = 170;
	export let minimumListHeight = 223;
	export let itemHeight = 24;
	export let itemLabelLeftPadding = 8;
	export let backgroundColor = 'var(--lvui-color-panel-bg03)';

	const dispatch = createEventDispatcher<{
		itemTriggered: { index: number; item: any };
		toolbarIconTriggered: { index: number; source: string };
		footerButtonTriggered: { index: number; config: any };
	}>();

	$: safeItems = Array.isArray(items) ? items : [];

	function itemLabel(entry: any): string {
		if (typeof entry === 'string') return entry;
		return String(entry?.label ?? entry?.text ?? entry?.title ?? '');
	}

	function itemEnabled(entry: any): boolean {
		return !(entry && typeof entry === 'object' && entry.enabled === false);
	}
</script>

<div class="lvui-list" style={`--lvui-list-w:${listWidth}px; --lvui-list-min-h:${minimumListHeight}px; --lvui-list-item-h:${itemHeight}px; --lvui-list-label-pad:${itemLabelLeftPadding}px; --lvui-list-bg:${backgroundColor};`}>
	{#if toolbarVisible}
		<ListToolbar
			icon1={toolbarIcon1}
			icon2={toolbarIcon2}
			icon3={toolbarIcon3}
			{interactive}
			on:iconClicked={(event) => dispatch('toolbarIconTriggered', event.detail)}
		/>
	{/if}

	<div class="items">
		{#each safeItems as item, index (item?.id ?? index)}
			<div class="row" style={`min-height:var(--lvui-list-item-h, 24px); padding-left:var(--lvui-list-label-pad, 8px);`}>
				<ListItem
					label={itemLabel(item)}
					selected={(item?.selected ?? false) || index === selectedIndex}
					disabled={!interactive || !itemEnabled(item)}
					on:click={() => { selectedIndex = index; dispatch('itemTriggered', { index, item }); }}
				/>
			</div>
		{/each}
	</div>

	{#if footerVisible}
		<ListFooter
			button1={footerButton1}
			button2={footerButton2}
			button3={footerButton3}
			{interactive}
			on:buttonClicked={(event) => dispatch('footerButtonTriggered', event.detail)}
		/>
	{/if}
</div>

<style>
	.lvui-list {
		display: flex;
		flex-direction: column;
		width: var(--lvui-list-w, 170px);
		min-height: var(--lvui-list-min-h, 223px);
		background: var(--lvui-list-bg, var(--lvui-color-panel-bg03));
	}

	.items {
		flex: 1;
		display: flex;
		flex-direction: column;
	}

	.row {
		display: flex;
		align-items: center;
	}
</style>
