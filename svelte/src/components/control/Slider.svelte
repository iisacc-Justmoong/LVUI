<script lang="ts">
  export let value = 0;
  export let from = 0;
  export let to = 100;
  export let step = 1;
  export let label = 'Value';
  export let disabled = false;
  export let showValue = true;
  // The browser owns pointer and keyboard input; the CSS track only reflects the bound value.
  $: progress = Math.max(0, Math.min(100, (value - from) / Math.max(to - from, Number.EPSILON) * 100));
</script>
<label class="lvui-field lvui-slider-field" data-disabled={disabled}>
  <span class="lvui-field__label">{label}{#if showValue}<output> · {value}</output>{/if}</span>
  <input {...$$restProps} class="lvui-slider" type="range" min={from} max={to} {step} bind:value {disabled} style={`--lvui-slider-progress:${progress}%;${$$restProps.style ?? ""}`} on:input on:change />
</label>
