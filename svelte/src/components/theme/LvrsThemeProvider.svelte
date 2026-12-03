<script lang="ts">
  // The legacy tag is retained as a container; LVUI's shared stylesheet supplies the theme.
  export let as: keyof HTMLElementTagNameMap = 'div';
</script>
<svelte:element this={as} class="lvui-theme-provider"><slot /></svelte:element>
