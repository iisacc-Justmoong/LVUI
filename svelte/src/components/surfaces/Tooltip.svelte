<script lang="ts">
  import type { Snippet } from 'svelte';
  import tooltipBody from '../../design-assets/tooltip-body.svg';
  let { text = '', children }: { text?: string; children?: Snippet } = $props();
  const id = $props.id();

  // Associate the visible description with the caller's first focusable child and restore it on removal.
  function describe(node: HTMLElement) {
    const target = node.querySelector<HTMLElement>('button, a, input, select, textarea, [tabindex]');
    const previous = target?.getAttribute('aria-describedby');
    target?.setAttribute('aria-describedby', [previous, id].filter(Boolean).join(' '));
    return { destroy() {
      if (previous) target?.setAttribute('aria-describedby', previous);
      else target?.removeAttribute('aria-describedby');
    }};
  }
</script>
<span class="lvui-tooltip" use:describe>
  {@render children?.()}
  <span class="lvui-tooltip__text" role="tooltip" {id}><img src={tooltipBody} alt="" aria-hidden="true" /><span>{text}</span></span>
</span>
