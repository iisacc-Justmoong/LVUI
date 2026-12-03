<script lang="ts">
	import type { LabelAlign, LabelVariant } from '../../types.js';

	export let text = '';
	export let variant: LabelVariant = 'description';
	export let color: string | undefined = undefined;
	export let align: LabelAlign = 'left';
	export let block = false;
	export let truncate = false;
	export let clamp = 0;

	const styleMap: Record<LabelVariant, { size: string; weight: string; lineHeight: string; color: string }> = {
		title: {
			size: 'var(--lvui-text-title-size, 26px)',
			weight: 'var(--lvui-text-title-weight, 700)',
			lineHeight: 'var(--lvui-text-title-line-height, 26px)',
			color: 'var(--lvui-color-text-primary)'
		},
		title2: {
			size: 'var(--lvui-text-title2-size, 22px)',
			weight: 'var(--lvui-text-title2-weight, 700)',
			lineHeight: 'var(--lvui-text-title2-line-height, 22px)',
			color: 'var(--lvui-color-text-primary)'
		},
		header: {
			size: 'var(--lvui-text-header-size, 17px)',
			weight: 'var(--lvui-text-header-weight, 600)',
			lineHeight: 'var(--lvui-text-header-line-height, 17px)',
			color: 'var(--lvui-color-text-primary)'
		},
		header2: {
			size: 'var(--lvui-text-header2-size, 15px)',
			weight: 'var(--lvui-text-header2-weight, 600)',
			lineHeight: 'var(--lvui-text-header2-line-height, 15px)',
			color: 'var(--lvui-color-text-primary)'
		},
		body: {
			size: 'var(--lvui-text-body-size, 12px)',
			weight: 'var(--lvui-text-body-weight, 500)',
			lineHeight: 'var(--lvui-text-body-line-height, 12px)',
			color: 'var(--lvui-color-text-body)'
		},
		description: {
			size: 'var(--lvui-text-description-size, 12px)',
			weight: 'var(--lvui-text-description-weight, 600)',
			lineHeight: 'var(--lvui-text-description-line-height, 12px)',
			color: 'var(--lvui-color-text-description)'
		},
		caption: {
			size: 'var(--lvui-text-caption-size, 11px)',
			weight: 'var(--lvui-text-caption-weight, 400)',
			lineHeight: 'var(--lvui-text-caption-line-height, 11px)',
			color: 'var(--lvui-color-text-caption)'
		},
		disabled: {
			size: 'var(--lvui-text-caption-size, 11px)',
			weight: 'var(--lvui-text-caption-weight, 400)',
			lineHeight: 'var(--lvui-text-caption-line-height, 11px)',
			color: 'var(--lvui-color-text-disabled)'
		}
	};

	$: styleToken = styleMap[variant];
	$: resolvedColor = color ?? styleToken.color;
	$: styleText = [
		`font-size: ${styleToken.size}`,
		`font-weight: ${styleToken.weight}`,
		`line-height: ${styleToken.lineHeight}`,
		`color: ${resolvedColor}`,
		`text-align: ${align}`
	].join('; ');
</script>

<span
	class="lvui-label {block ? 'is-block' : ''} {truncate ? 'is-truncate' : ''} {clamp > 0 ? 'is-clamp' : ''}"
	style={styleText}
	style:--lvui-label-clamp={clamp}
>
	{#if text}
		{text}
	{:else}
		<slot />
	{/if}
</span>

<style>
	.lvui-label {
		display: inline;
		font-family: var(--lvui-font-body, "Pretendard", "Apple SD Gothic Neo", "Noto Sans KR", sans-serif);
		letter-spacing: 0;
	}

	.lvui-label.is-block {
		display: block;
	}

	.lvui-label.is-truncate {
		overflow: hidden;
		white-space: nowrap;
		text-overflow: ellipsis;
	}

	.lvui-label.is-clamp {
		display: -webkit-box;
		-webkit-box-orient: vertical;
		-webkit-line-clamp: var(--lvui-label-clamp);
		line-clamp: var(--lvui-label-clamp);
		overflow: hidden;
	}
</style>
