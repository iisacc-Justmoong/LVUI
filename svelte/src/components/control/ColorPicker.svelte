<script lang="ts">
  import { createEventDispatcher } from 'svelte';
  import { defaultColor } from '../../color-default.js';
  import { hexToHsv, hsvToHex } from '../../color.js';
  import spectrum from '../../design-assets/color-hue-spectrum.png';
  import triangle from '../../design-assets/color-saturation-triangle.svg';
  import hueSelection from '../../design-assets/color-hue-selection.svg';
  import svSelection from '../../design-assets/color-sv-selection.svg';
  import PushButton from './PushButton.svelte';

  export let value = defaultColor;
  export let label = 'Color';
  export let disabled = false;
  export let recentColors: string[] = [];
  const dispatch = createEventDispatcher<{input: string; change: string; apply: string; cancel: void}>();
  $: hsv = hexToHsv(value);
  $: angle = (90 - hsv.h) * Math.PI / 180;
  $: hueX = 148 + Math.cos(angle) * 100 - 9;
  $: hueY = 116 + Math.sin(angle) * 100 - 9;
  $: hueWeight = hsv.v / 100 * hsv.s / 100;
  $: whiteWeight = hsv.v / 100 * (1 - hsv.s / 100);
  $: svX = 106 + 126 * hueWeight - 8;
  $: svY = 189 - 146 * whiteWeight - 73 * hueWeight - 8;

  // Visual state is derived from the supplied value; no application state is retained.
  function update(h: number, s: number, v: number) {
    if (disabled) return;
    value = hsvToHex(h, s, v);
    dispatch('input', value);
  }
  function selectPoint(event: PointerEvent) {
    if (disabled || (event.type === 'pointermove' && !event.buttons)) return;
    const element = event.currentTarget as HTMLElement;
    if (event.type === 'pointerdown') element.setPointerCapture(event.pointerId);
    const bounds = element.getBoundingClientRect();
    const x = event.clientX - bounds.left;
    const y = event.clientY - bounds.top;
    const dx = x - 148;
    const dy = y - 116;
    if (Math.hypot(dx, dy) >= 78) {
      update((90 - Math.atan2(dy, dx) * 180 / Math.PI + 360) % 360, hsv.s, hsv.v);
    } else {
      const huePart = Math.max(0, Math.min(1, (x - 106) / 126));
      const whitePart = Math.max(0, Math.min(1 - huePart, (189 - y - 73 * huePart) / 146));
      const brightness = huePart + whitePart;
      update(hsv.h, brightness ? huePart / brightness * 100 : 0, brightness * 100);
    }
  }
  function inputHex(event: Event) {
    const text = (event.currentTarget as HTMLInputElement).value.replace(/^#/, '');
    if (/^[0-9a-f]{6}$/i.test(text)) { value = `#${text.toLowerCase()}`; dispatch('change', value); }
  }
</script>
<div {...$$restProps} class="lvui-color-picker" role="group" aria-label={label} data-disabled={disabled || undefined} style={`--lvui-picker-hue:${hsvToHex(hsv.h, 100, 100)}`}>
  <div class="lvui-color-picker__channels">
    {#each [{name:'H', value:hsv.h, max:360, suffix:'°'}, {name:'S', value:hsv.s, max:100, suffix:'%'}, {name:'B', value:hsv.v, max:100, suffix:'%'}] as channel}
      <label class="lvui-color-picker__channel" data-channel={channel.name}>
        <span>{channel.name}</span>
        <input class="lvui-slider" type="range" min="0" max={channel.max} value={channel.value} {disabled} aria-label={channel.name === 'H' ? 'Hue' : channel.name === 'S' ? 'Saturation' : 'Brightness'}
          on:input={(event) => update(channel.name === 'H' ? Number(event.currentTarget.value) : hsv.h, channel.name === 'S' ? Number(event.currentTarget.value) : hsv.s, channel.name === 'B' ? Number(event.currentTarget.value) : hsv.v)} />
        <output>{Math.round(channel.value)}</output><span>{channel.suffix}</span>
      </label>
    {/each}
  </div>
  <div class="lvui-color-picker__wheel" on:pointerdown={selectPoint} on:pointermove={selectPoint} role="presentation">
    <img class="lvui-color-picker__spectrum" src={spectrum} alt="" aria-hidden="true" />
    <img class="lvui-color-picker__triangle" src={triangle} alt="" aria-hidden="true" style={`filter:hue-rotate(${hsv.h - 260}deg)`} />
    <img class="lvui-color-picker__hue-marker" src={hueSelection} alt="" aria-hidden="true" style={`left:${hueX}px;top:${hueY}px`} />
    <img class="lvui-color-picker__sv-marker" src={svSelection} alt="" aria-hidden="true" style={`left:${svX}px;top:${svY}px`} />
  </div>
  <div class="lvui-color-picker__divider"></div>
  <div class="lvui-color-picker__values">
    <label class="lvui-color-picker__swatch" style={`background:${value}`}><input type="color" bind:value {disabled} aria-label={label} on:input={() => dispatch('input', value)} on:change={() => dispatch('change', value)} /></label>
    <label>Hex <input type="text" value={value.slice(1).toUpperCase()} maxlength="6" {disabled} aria-label="Hex color" on:change={inputHex} /></label>
  </div>
  {#if recentColors.length}
    <div class="lvui-color-picker__recent"><span>Recent</span>{#each recentColors as color}<button type="button" style={`background:${color}`} aria-label={`Select ${color}`} {disabled} on:click={() => {value = color; dispatch('change', value);}}></button>{/each}</div>
  {/if}
  <div class="lvui-color-picker__actions"><PushButton text="Cancel" tone="default" {disabled} on:click={() => dispatch('cancel')} /><PushButton text="Apply" tone="primary" {disabled} on:click={() => dispatch('apply', value)} /></div>
</div>
