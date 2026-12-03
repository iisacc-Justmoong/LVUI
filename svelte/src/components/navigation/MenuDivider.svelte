<script lang="ts">
	export let axis: 'horizontal' | 'vertical' = 'horizontal';
	export let dividerColor = 'var(--lvui-color-context-divider)';
	export let thickness = 1;
	export let crossPadding = 1;
	export let lineLength = 220;

	$: vertical = axis === 'vertical';
</script>

<div class="lvui-menu-divider" style={`--lvui-divider-color:${dividerColor}; --lvui-divider-thickness:${thickness}px; --lvui-divider-pad:${crossPadding}px; --lvui-divider-length:${lineLength}px;`} data-axis={axis}></div>

<style>
	.lvui-menu-divider {
		position: relative;
		display: block;
	}

	.lvui-menu-divider[data-axis='horizontal'] {
		width: var(--lvui-divider-length, 220px);
		height: calc(var(--lvui-divider-thickness, 1px) + var(--lvui-divider-pad, 1px) * 2);
	}

	.lvui-menu-divider[data-axis='vertical'] {
		width: calc(var(--lvui-divider-thickness, 1px) + var(--lvui-divider-pad, 1px) * 2);
		height: var(--lvui-divider-length, 220px);
	}

	.lvui-menu-divider::before {
		content: '';
		position: absolute;
		background: var(--lvui-divider-color, var(--lvui-color-context-divider));
	}

	.lvui-menu-divider[data-axis='horizontal']::before {
		left: 0;
		right: 0;
		top: 50%;
		height: var(--lvui-divider-thickness, 1px);
		transform: translateY(-50%);
	}

	.lvui-menu-divider[data-axis='vertical']::before {
		top: 0;
		bottom: 0;
		left: 50%;
		width: var(--lvui-divider-thickness, 1px);
		transform: translateX(-50%);
	}
</style>
