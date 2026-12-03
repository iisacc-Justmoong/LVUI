<script lang="ts">import MenuItem from './MenuItem.svelte';</script>
<MenuItem {...$$restProps} context on:trigger><slot /></MenuItem>
