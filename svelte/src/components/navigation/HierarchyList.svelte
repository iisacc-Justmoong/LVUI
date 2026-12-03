<script lang="ts">
	import { createEventDispatcher } from 'svelte';
	import HierarchyItem from './HierarchyItem.svelte';

	export let model: any[] = [];
	export let childrenRole = 'children';
	export let itemIdRole = 'itemId';
	export let itemKeyRole = 'key';
	export let labelRole = 'label';
	export let iconNameRole = 'iconName';
	export let iconSourceRole = 'iconSource';
	export let iconGlyphRole = 'iconGlyph';
	export let enabledRole = 'enabled';
	export let expandedRole = 'expanded';
	export let showChevronRole = 'showChevron';
	export let autoExpandDepth = 1;
	export let activeItem: any = null;
	export let activeItemId: number | string = -1;
	export let activeItemKey = '';
	export let command: '' | 'expandAll' | 'collapseAll' | 'activateById' | 'activateByKey' = '';
	export let commandArg: any = null;
	export let commandVersion = 0;

	const dispatch = createEventDispatcher<{
		activeChanged: { item: any; itemId: any; index: number };
		expansionChanged: { item: any; expanded: boolean; index: number };
		ensureVisibleRequested: { y: number; height: number };
	}>();

	// Explicit local choices override model defaults without mutating caller-owned nodes.
	let expandedKeys = new Map<string, boolean>();
	let lastCommandVersion = -1;

	function roleValue(item: any, role: string, fallback: any): any {
		if (!item || typeof item !== 'object') return fallback;
		return item[role] ?? fallback;
	}

	function nodeKey(item: any, index: number, parentKey: string, keyRole: string): string {
		const explicit = roleValue(item, keyRole, '');
		if (String(explicit).length > 0) return String(explicit);
		return `${parentKey}/${index}`;
	}

	function isExpanded(item: any, depth: number, key: string, options: FlatOptions): boolean {
		if (options.expandedKeys.has(key)) return options.expandedKeys.get(key) === true;
		const byModel = roleValue(item, options.expandedRole, undefined);
		if (typeof byModel === 'boolean') return byModel;
		return depth < options.autoExpandDepth;
	}

	interface FlatOptions {
		expandedKeys: Map<string, boolean>;
		autoExpandDepth: number;
		childrenRole: string;
		itemIdRole: string;
		itemKeyRole: string;
		labelRole: string;
		iconNameRole: string;
		iconSourceRole: string;
		iconGlyphRole: string;
		enabledRole: string;
		expandedRole: string;
		showChevronRole: string;
	}

	interface FlatEntry {
		item: any;
		depth: number;
		key: string;
		id: any;
		label: string;
		iconName: string;
		iconSource: string;
		iconGlyph: string;
		enabled: boolean;
		expanded: boolean;
		showChevron: boolean;
	}

	function flatten(items: any[], options: FlatOptions, depth = 0, parentKey = 'root'): FlatEntry[] {
		const result: FlatEntry[] = [];
		(items ?? []).forEach((item, index) => {
			const key = nodeKey(item, index, parentKey, options.itemKeyRole);
			const children = Array.isArray(item?.[options.childrenRole]) ? item[options.childrenRole] : [];
			const expanded = isExpanded(item, depth, key, options);
			const entry: FlatEntry = {
				item,
				depth,
				key,
				id: roleValue(item, options.itemIdRole, index),
				label: String(roleValue(item, options.labelRole, item?.label ?? item?.text ?? 'Item')),
				iconName: String(roleValue(item, options.iconNameRole, '')),
				iconSource: String(roleValue(item, options.iconSourceRole, '')),
				iconGlyph: String(roleValue(item, options.iconGlyphRole, '')),
				enabled: roleValue(item, options.enabledRole, true) !== false,
				expanded,
				showChevron: roleValue(item, options.showChevronRole, children.length > 0) !== false && children.length > 0
			};
			result.push(entry);
			if (children.length > 0 && expanded) {
				result.push(...flatten(children, options, depth + 1, key));
			}
		});
		return result;
	}

	// Dependencies used by flatten are explicit so a visual state change rebuilds the rows.
	$: flat = flatten(Array.isArray(model) ? model : [], {
		expandedKeys, autoExpandDepth, childrenRole, itemIdRole, itemKeyRole, labelRole,
		iconNameRole, iconSourceRole, iconGlyphRole, enabledRole, expandedRole, showChevronRole
	});

	function activate(entry: FlatEntry, index: number): void {
		activeItem = entry.item;
		activeItemId = entry.id;
		activeItemKey = entry.key;
		dispatch('activeChanged', { item: entry.item, itemId: entry.id, index });
		dispatch('ensureVisibleRequested', { y: index * 28, height: 28 });
	}

	function toggle(entry: FlatEntry, index: number): void {
		const expanded = !entry.expanded;
		expandedKeys = new Map(expandedKeys).set(entry.key, expanded);
		dispatch('expansionChanged', { item: entry.item, expanded, index });
	}

	// Walk the supplied tree, including hidden descendants, for bulk disclosure changes.
	function setAllExpanded(expand: boolean, keepRootExpanded = false): void {
		const next = new Map<string, boolean>();
		function visit(items: any[], depth: number, parentKey: string): void {
			items.forEach((item, index) => {
				const key = nodeKey(item, index, parentKey, itemKeyRole);
				const children = Array.isArray(item?.[childrenRole]) ? item[childrenRole] : [];
				if (children.length) {
					next.set(key, expand || (keepRootExpanded && depth === 0));
					visit(children, depth + 1, key);
				}
			});
		}
		visit(Array.isArray(model) ? model : [], 0, 'root');
		expandedKeys = next;
	}

	function activateByIdInternal(id: any): boolean {
		const index = flat.findIndex((entry) => entry.id === id);
		if (index < 0) return false;
		activate(flat[index], index);
		return true;
	}

	function activateByKeyInternal(key: string): boolean {
		const index = flat.findIndex((entry) => entry.key === key);
		if (index < 0) return false;
		activate(flat[index], index);
		return true;
	}

	$: {
		if (commandVersion === lastCommandVersion) {
			// no-op
		} else {
			lastCommandVersion = commandVersion;
			if (command === 'expandAll') setAllExpanded(true);
			if (command === 'collapseAll') setAllExpanded(false, !!commandArg);
			if (command === 'activateById') activateByIdInternal(commandArg);
			if (command === 'activateByKey') activateByKeyInternal(String(commandArg ?? ''));
		}
	}
</script>

<div class="lvui-hierarchy-list">
	{#each flat as entry, index (entry.key)}
		<HierarchyItem
			itemId={entry.id}
			itemKey={entry.key}
			label={entry.label}
			iconName={entry.iconName}
			iconSource={entry.iconSource}
			iconGlyph={entry.iconGlyph}
			showChevron={entry.showChevron}
			expanded={entry.expanded}
			selected={activeItemKey === entry.key}
			indentLevel={entry.depth}
			disabled={!entry.enabled}
			on:activate={() => activate(entry, index)}
			on:toggle={() => toggle(entry, index)}
		/>
	{/each}
	<slot />
</div>

<style>
	.lvui-hierarchy-list {
		display: flex;
		flex-direction: column;
	}
</style>
