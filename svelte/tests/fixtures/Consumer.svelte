<script>
  import { CheckBox, ContextMenu, HierarchyList, InputField, Modal, PushButton, Tooltip } from 'lvui-svelte';

  let name = $state('');
  let accepted = $state(false);
  let dialogOpen = $state(false);
  let menuOpen = $state(true);
  let selectedFile = $state('');
</script>

<InputField label="Name" bind:text={name} />
<InputField type="file" label="Activity JSON" name="activityFile" accept=".json" on:change={(event) => selectedFile = event.target.files?.[0]?.name ?? ''} />
<output data-testid="selected-file">{selectedFile}</output>
<CheckBox text="Accept" bind:checked={accepted} />
<output data-testid="state">{name}:{accepted ? 'yes' : 'no'}</output>
<output data-testid="dialog-state">{dialogOpen ? 'open' : 'closed'}</output>
<Tooltip text="Open confirmation">
  <PushButton text="Open" onclick={() => dialogOpen = true} />
</Tooltip>
<Modal title="Confirmation" bind:open={dialogOpen}>Ready</Modal>
<HierarchyList model={[{key: 'root', label: 'Root', children: [{key: 'child', label: 'Child'}]}]} />
<ContextMenu bind:open={menuOpen} items={[{label: 'First'}, {label: 'Unavailable', disabled: true}, {label: 'Last'}]} />
