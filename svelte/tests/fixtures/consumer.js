import { flushSync, mount, unmount } from 'svelte';
import Consumer from './Consumer.svelte';

export function attach(target) {
  return mount(Consumer, { target });
}
export { flushSync, unmount };
