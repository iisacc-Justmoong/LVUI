<script lang="ts">
  export let text = '';
  export let checked = false;
  export let disabled = false;
  export let name = '';
</script>
<label class="lvui-check-control">
  <input {...$$restProps} type="checkbox" role="switch" bind:checked {name} {disabled} aria-label={text || $$restProps['aria-label'] || 'Toggle'} on:change />
  <span class="lvui-switch-track lvui-motion-visual" aria-hidden="true"><span class="lvui-switch-knob"></span></span><span>{text}</span>
</label>
