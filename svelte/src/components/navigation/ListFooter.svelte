<script lang="ts">
	import { createEventDispatcher } from 'svelte';
	import IconButton from '../control/IconButton.svelte';
	import IconMenuButton from '../control/IconMenuButton.svelte';

	export let button1: any = { type: 'icon', iconName: 'addFile' };
	export let button2: any = { type: 'icon', iconName: 'generaldelete' };
	export let button3: any = { type: 'icon', iconName: 'settings' };
	export let horizontalPadding = 2;
	export let verticalPadding = 2;
	export let spacing = 0;
	export let interactive = true;

	const dispatch = createEventDispatcher<{ buttonClicked: { index: number; config: any } }>();

	$: buttons = [button1, button2, button3];

	function isMenu(config: any): boolean {
		const type = String(config?.type ?? config?.kind ?? 'icon').toLowerCase();
		return type === 'menu' || type === 'iconmenu' || type === 'iconmenubutton';
	}

	function onClick(index: number, config: any): void {
		if (typeof config?.onClicked === 'function') config.onClicked();
		dispatch('buttonClicked', { index, config });
	}
</script>

<div class="lvui-list-footer" style={`--lvui-lf-pad-x:${horizontalPadding}px; --lvui-lf-pad-y:${verticalPadding}px; --lvui-lf-gap:${spacing}px;`}>
	{#each buttons as config, index (index)}
		{#if isMenu(config)}
			<IconMenuButton
				iconName={String(config?.iconName ?? '')}
				iconSource={String(config?.iconSource ?? '')}
				iconGlyph={String(config?.iconGlyph ?? '')}
				tone="borderless"
				disabled={!interactive || config?.enabled === false}
				on:click={() => onClick(index, config)}
			/>
		{:else}
			<IconButton
				iconName={String(config?.iconName ?? '')}
				iconSource={String(config?.iconSource ?? '')}
				iconGlyph={String(config?.iconGlyph ?? '')}
				tone="borderless"
				disabled={!interactive || config?.enabled === false}
				on:click={() => onClick(index, config)}
			/>
		{/if}
	{/each}
</div>

<style>
	.lvui-list-footer {
		display: inline-flex;
		align-items: center;
		gap: var(--lvui-lf-gap, 0px);
		padding: var(--lvui-lf-pad-y, 2px) var(--lvui-lf-pad-x, 2px);
	}
</style>
