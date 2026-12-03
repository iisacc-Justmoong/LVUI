<script lang="ts">
  import upDownPrimary from '../../design-assets/stepper-updown-primary.svg';
  import upDownBorderless from '../../design-assets/stepper-updown-borderless.svg';
  import upPrimary from '../../design-assets/stepper-up-primary.svg';
  import upBorderless from '../../design-assets/stepper-up-borderless.svg';
  import downPrimary from '../../design-assets/stepper-down-primary.svg';
  import downBorderless from '../../design-assets/stepper-down-borderless.svg';

  export let value = 0;
  export let from = 0;
  export let to = 100;
  export let step = 1;
  export let label = 'Quantity';
  export let disabled = false;
  export let arrow: 'updown' | 'up' | 'down' = 'updown';
  export let tone: 'primary' | 'borderless' = 'primary';

  $: asset = arrow === 'up' ? (tone === 'primary' ? upPrimary : upBorderless)
    : arrow === 'down' ? (tone === 'primary' ? downPrimary : downBorderless)
    : (tone === 'primary' ? upDownPrimary : upDownBorderless);
  // Value is owned by the caller through binding; input is clamped before the update.
  function change(direction: number) {
    value = Math.max(from, Math.min(to, Number((value + direction * step).toFixed(10))));
  }
</script>
<span class="lvui-stepper" data-disabled={disabled || undefined}>
  <img src={asset} alt="" aria-hidden="true" />
  {#if arrow !== 'down'}<button {...$$restProps} class="lvui-stepper__up" type="button" aria-label={`Increase ${label}`} disabled={disabled || value >= to} on:click={() => change(1)}></button>{/if}
  {#if arrow !== 'up'}<button class="lvui-stepper__down" type="button" aria-label={`Decrease ${label}`} disabled={disabled || value <= from} on:click={() => change(-1)}></button>{/if}
</span>
