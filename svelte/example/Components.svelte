<script>
  import { InputField, PanelMaterial, PushButton } from 'lvui-svelte';
  let name = $state('');
</script>

<PanelMaterial>
  <InputField label="Project name" bind:text={name} />
  <PushButton text="Create" />
</PanelMaterial>
