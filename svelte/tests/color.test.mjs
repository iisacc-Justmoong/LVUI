import assert from 'node:assert/strict';
import { test } from 'node:test';
import { hexToHsv, hsvToHex } from '../src/color.js';

test('color controls round-trip primary and neutral sRGB values', () => {
  for (const value of ['#ff0000', '#00ff00', '#0000ff', '#ffffff', '#000000', '#8453e5']) {
    const {h, s, v} = hexToHsv(value);
    assert.equal(hsvToHex(h, s, v), value);
  }
});

test('color channels clamp and hue wraps without touching external state', () => {
  assert.equal(hsvToHex(360, 100, 100), '#ff0000');
  assert.equal(hsvToHex(-120, 100, 100), '#0000ff');
  assert.equal(hsvToHex(0, 0, -5), '#000000');
  assert.equal(hsvToHex(0, 0, 200), '#ffffff');
});
