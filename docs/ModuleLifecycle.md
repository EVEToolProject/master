# Module lifecycle and hot reload

## Required operations

Runtime modules that are designed to be reloadable support `Load` and safe `Unload` while the application remains running. Hot reload is simply successful Unload followed by Load of the current binary on disk, regardless of whether the binary changed. No separate Restart operation, reload subsystem, file-change detection, state transfer, or automatic rollback is required. A convenience Reload wrapper is permissible but not necessary.

- Load opens the current library, resolves and validates its entry points and ABI, creates and initializes the module and exposes its objects only when ready.
- Unload requests consumer cleanup, stops module activity, destroys module-owned objects and closes its library safely. Failed cleanup or a remaining active call must prevent unsafe unloading.

The host, Core and required shared infrastructure remain loaded. A successful `dlclose` alone does not prove the old library was unmapped or that a subsequent Load runs fresh code. Reloadable modules must actually meet the fresh-code contract; do not use resident/NODELETE or retain old generations as a silent replacement for unloading. Diagnose loader references, symbol visibility, GNU-unique symbols, TLS/static lifetime and other relevant barriers. Use safe replacement of on-disk binaries rather than overwriting mapped files in place.

## Exported-object contract (approved)

Every object exported from a module to external consumers is provided through a managed container/reference that holds access to the object and a consumer-supplied cleanup callback. The provider/framework tracks these registrations. On request, the callback must perform all consumer-specific cleanup: remove UI integrations, disconnect signals, release references and stop use of the object. This allows the provider to safely unload without knowing application-specific cleanup details. Multiple independent consumers require their own tracked registrations. The consumer must not retain independent references, raw pointers, callbacks or active work after releasing the container.

The provider owns or otherwise defines the lifetime of the exported object; a reference container is not necessarily the object's owner. Destruction and registration lifetimes must be explicitly defined. A consumer that is itself unloadable must remove registrations containing its code/data before its own unload. All callbacks and their captured state must be destroyed while their defining library is still loaded.

## Suggested implementation safeguards (not fixed API)

- Prefer move-only RAII handles with automatic deregistration, stable Core-owned registration records and explicit reset/release. Allow the callback to release its own handle without invalidating the current callback invocation.
- Mark a module as unloading, reject new acquisitions and coordinate outstanding calls. Do not hold a registry mutex while invoking consumer callbacks. Prevent reentrant/nested unload from closing any library whose code is executing. Define threading and GUI-thread dispatch policy before implementation.
- Verify tracked references/calls are gone before destroying objects and closing the library. Do not confuse an empty registry with proof that arbitrary raw pointers or untracked work are gone; this is a contract between modules and consumers.
- Quiesce timers, asynchronous work, background threads and callbacks, clear external registrations and destroy plugin-owned objects/deleters before closing the library. Cleanup that fails or leaves unresolved ownership must keep the library loaded and report failure, not force unload.

Exact ordering between internal quiescence and consumer cleanup depends on the contracts; consumer cleanup may still need valid provider objects. Avoid deadlocks and blocking the GTK thread waiting for callbacks that need it. No mandatory cascade reload: a consumer may disable the affected feature and release its references without being unloaded itself. Reacquisition on subsequent Load is a design issue to address when required.

## Validation

Test repeated Load/Unload, same-version reload and changed-binary reload. On Linux verify actual mappings (e.g. `/proc/self/maps`) and observable changed implementation, not just absence of crashes. Test multiple consumers, cleanup callback self-release, active work, failure handling, unloading consumers, and GTK integration. Test with the supported toolchain and GTK/GLib versions. See [GUI conventions](GuiConventions.md).
