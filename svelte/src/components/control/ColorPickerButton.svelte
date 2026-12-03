<script lang="ts">
  import hueSpectrum from '../../design-assets/color-hue-spectrum.png';
  import { defaultColor } from '../../color-default.js';
  export let value = defaultColor;
  export let label = 'Color';
  export let disabled = false;
</script>
<label class="lvui-color-picker-button" data-disabled={disabled || undefined}>
  <span class="lvui-color-picker-button__well" aria-hidden="true" style={`background-image:url('${hueSpectrum}')`}><span style={`background:${value}`}></span></span>
  <input {...$$restProps} type="color" bind:value {disabled} aria-label={label} on:input on:change />
</label>
