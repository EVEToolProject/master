# Migration

Roadmap, not an implementation assignment:

1. Implement ModuleFramework and prove actual reload, including composition-based GTK integration.
2. Agree on module boundaries and extract functional modules incrementally from the existing private monolith. Retain private multibox code in its repository.
3. Move the shared GUI and integration into `EVEToolProject/master` after module extraction. Keep the Multibox GUI usable without its server: an Instances tab library and a minimal standalone GUI with a separate log window.
4. Validate standalone and integrated builds, optional modules, and public Linux/WSL configurations.

Module boundaries, concrete API/ABI, shared service placement and private checkout mechanism remain open until agreed.
