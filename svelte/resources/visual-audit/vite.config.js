import { fileURLToPath } from 'node:url';
import { svelte } from '@sveltejs/vite-plugin-svelte';

export default {
  root: fileURLToPath(new URL('.', import.meta.url)),
  cacheDir: fileURLToPath(new URL('../../build/audit-vite-cache', import.meta.url)),
  plugins: [svelte()],
  server: { host: '127.0.0.1', port: 4173, strictPort: true }
};
