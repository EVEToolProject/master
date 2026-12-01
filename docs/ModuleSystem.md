# Module system

## Runtime lifecycle

- Runtime modules use `dlopen/dlsym/dlclose`, C-linkage creation/destruction entry points and C++ abstract virtual interfaces with compatible ABI. Check compatibility before using a module. Do not wrap every C++ method in C.
- Hot reload is successful Unload followed by Load of the current binary, even if unchanged. Reloadable modules must actually unload and execute fresh code on the next Load; retaining old generations or NODELETE is not equivalent. No required file-change detection, state transfer, rollback or cascade reload.
- Every exported object is accessed through a tracked reference/container with a consumer-supplied cleanup callback. Each consumer has its own registration. The callback releases its references and integrations; the provider/framework must not know consumer-specific cleanup. The provider defines object lifetime; a reference need not own the object.
- Unload must stop module activity, request consumer cleanup and destroy module-owned objects/callbacks before closing the library. Remaining references, active calls or failed cleanup prevent unload. Unloadable consumers must release their registrations before unloading themselves.
- Verify same-version and changed-binary reload, actual library unmapping and a representative GTK module.

## GUI integration

Use GTK4/gtkmm with one host application/main loop.

- Use composition instead of GTK/gtkmm widget inheritance for all new and migrated GUI classes, including non-reloadable modules. Ordinary C++ classes contain standard GTK widgets and expose a root widget accessor. Prefer signals, event controllers and draw callbacks over virtual overrides.
- Reloadable modules must not register custom GTypes referencing unloadable code. Exceptions require an explicitly approved lifetime design.
- The host detaches module UI and releases its references through consumer cleanup callbacks; module code cleans up its own callbacks and widgets. GUI cleanup runs on the GTK thread. ModuleFramework remains GTK-independent.
