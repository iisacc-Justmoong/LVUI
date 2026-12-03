<script lang="ts">
  import PushButton from './PushButton.svelte';

  export let checked = false;
</script>
<PushButton iconMode={true} tone='borderless' iconName='generalprojectStructure' trailingIconName='generalchevronDown' aria-label='More actions' {...$$restProps} bind:checked on:click on:change><slot /></PushButton>
