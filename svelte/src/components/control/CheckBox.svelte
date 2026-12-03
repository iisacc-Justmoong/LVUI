<script lang="ts">
  import checkedAsset from '../../design-assets/checkbox-checked.svg';
  import disabledCheckedAsset from '../../design-assets/checkbox-disabled-checked.svg';
  export let text = '';
  export let checked = false;
  export let indeterminate = false;
  export let disabled = false;
  export let name = '';
  export let value = 'on';
</script>
<label class="lvui-check-control">
  <input {...$$restProps} type="checkbox" bind:checked bind:indeterminate {name} {value} {disabled} aria-label={text || $$restProps['aria-label'] || 'Checkbox'} on:change />
  <span class="lvui-indicator lvui-checkbox-indicator lvui-motion-visual" aria-hidden="true">{#if checked && !indeterminate}<img src={disabled ? disabledCheckedAsset : checkedAsset} alt="" />{/if}</span><span>{text}</span>
</label>
