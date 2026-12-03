<script lang="ts">
  export let href = '/';
  export let disabled = false;
</script>
<a {...$$restProps} href={disabled ? undefined : href} aria-disabled={disabled || undefined} tabindex={disabled ? -1 : undefined} class="lvui-link" on:click><span class="lvui-motion-visual"><slot>{href}</slot></span></a>
<style>.lvui-link{color:var(--lvui-color-primary);text-decoration:none;display:inline-flex}.lvui-link:hover{text-decoration:underline}.lvui-link:focus-visible{outline:2px solid var(--lvui-color-primary);outline-offset:3px}.lvui-link[aria-disabled]{opacity:.35}</style>
