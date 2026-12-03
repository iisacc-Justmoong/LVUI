<script lang="ts">
  import indicator from '../../design-assets/stepper-updown-primary.svg';
  export let items: Array<string | {label: string; value: string; disabled?: boolean}> = [];
  export let value = '';
  export let label = 'Select';
  export let disabled = false;
  export let name = '';
</script>
<label class="lvui-combobox" data-disabled={disabled || undefined}>
  <select {...$$restProps} {name} {disabled} aria-label={label} bind:value on:change>
    {#if items.length === 0}<option value="">{label}</option>{/if}
    {#each items as item}<option value={typeof item === 'string' ? item : item.value} disabled={typeof item !== 'string' && item.disabled}>{typeof item === 'string' ? item : item.label}</option>{/each}
  </select>
  <img src={indicator} alt="" aria-hidden="true" />
</label>
