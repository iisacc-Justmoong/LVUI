<script lang="ts">import PushButton from '../control/PushButton.svelte';</script>
<PushButton class="lvui-alert-button" {...$$restProps} on:click><slot>{$$restProps.text ?? ''}</slot></PushButton>
