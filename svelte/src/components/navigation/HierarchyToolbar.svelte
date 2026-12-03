<script lang="ts">
	import { createEventDispatcher } from 'svelte';
	import ToolbarButton from './ToolbarButton.svelte';

	export let buttonItems: any[] = [];
	export let activeIndex = -1;
	export let horizontalPadding = 8;
	export let verticalPadding = 2;
	export let spacing = 0;
	export let backgroundColor = 'var(--lvui-color-surface-sub)';

	const dispatch = createEventDispatcher<{
		activeChanged: { button: any; buttonId: any; index: number };
		buttonTriggered: { button: any; buttonId: any; index: number; item: any };
		buttonEventTriggered: { eventName: string; payload: any; index: number; item: any; buttonId: any };
	}>();

	function trigger(index: number, item: any): void {
		activeIndex = index;
		const buttonId = item?.buttonId ?? item?.id ?? index;
		dispatch('activeChanged', { button: item, buttonId, index });
		dispatch('buttonTriggered', { button: item, buttonId, index, item });
		const eventName = String(item?.eventName ?? item?.event ?? item?.action ?? '').trim();
		if (eventName.length > 0) {
			dispatch('buttonEventTriggered', {
				eventName,
				payload: item?.eventPayload ?? item?.payload ?? item,
				index,
				item,
				buttonId
			});
		}
		if (typeof item?.onClicked === 'function') item.onClicked({ index, item });
	}
</script>

<div class="lvui-hierarchy-toolbar" style={`--lvui-toolbar-pad-x:${horizontalPadding}px; --lvui-toolbar-pad-y:${verticalPadding}px; --lvui-toolbar-gap:${spacing}px; --lvui-toolbar-bg:${backgroundColor};`}>
	{#each buttonItems as item, index (item?.id ?? index)}
		<ToolbarButton
				buttonId={item?.buttonId ?? item?.id ?? index}
				iconName={String(item?.iconName ?? item?.icon ?? '')}
				iconSource={String(item?.iconSource ?? item?.source ?? '')}
				iconGlyph={String(item?.iconGlyph ?? '')}
				active={index === activeIndex}
				disabled={item?.enabled === false}
				on:click={() => trigger(index, item)}
			/>
	{/each}
	<slot />
</div>

<style>
	.lvui-hierarchy-toolbar {
		display: flex;
		align-items: center;
		gap: var(--lvui-toolbar-gap, 0px);
		padding: var(--lvui-toolbar-pad-y, 2px) var(--lvui-toolbar-pad-x, 8px);
		background: var(--lvui-toolbar-bg, var(--lvui-color-surface-sub));
	}
</style>
