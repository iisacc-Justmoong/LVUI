<script lang="ts">
  // Native details owns the local disclosure state; the application owns its content.
  export let open = false;
  export let text = 'Options';
</script>
<details {...$$restProps} class="lvui-popover" bind:open>
  <summary class="lvui-button"><span class="lvui-button__visual"><slot name="trigger">{text}</slot></span></summary>
  <div class="lvui-popover__panel lvui-material"><slot /></div>
</details>
