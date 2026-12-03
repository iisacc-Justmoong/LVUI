/** Convert an sRGB #RRGGBB value to hue, saturation and brightness without external state. */
export function hexToHsv(value) {
  const hex = /^#[0-9a-f]{6}$/i.test(value) ? value.slice(1) : '000000';
  const [r, g, b] = [0, 2, 4].map((offset) => parseInt(hex.slice(offset, offset + 2), 16) / 255);
  const max = Math.max(r, g, b);
  const min = Math.min(r, g, b);
  const delta = max - min;
  let h = 0;
  if (delta) {
    if (max === r) h = 60 * (((g - b) / delta) % 6);
    else if (max === g) h = 60 * ((b - r) / delta + 2);
    else h = 60 * ((r - g) / delta + 4);
  }
  return {h: (h + 360) % 360, s: max ? delta / max * 100 : 0, v: max * 100};
}

/** Convert finite HSV channels to a clamped sRGB color; invalid channels produce black. */
export function hsvToHex(hue, saturation, brightness) {
  if (![hue, saturation, brightness].every(Number.isFinite)) return '#000000';
  const h = ((hue % 360) + 360) % 360;
  const s = Math.max(0, Math.min(100, saturation)) / 100;
  const v = Math.max(0, Math.min(100, brightness)) / 100;
  const chroma = v * s;
  const x = chroma * (1 - Math.abs((h / 60) % 2 - 1));
  const m = v - chroma;
  const rgb = h < 60 ? [chroma, x, 0] : h < 120 ? [x, chroma, 0] :
    h < 180 ? [0, chroma, x] : h < 240 ? [0, x, chroma] :
    h < 300 ? [x, 0, chroma] : [chroma, 0, x];
  return '#' + rgb.map((channel) => Math.round((channel + m) * 255).toString(16).padStart(2, '0')).join('');
}
