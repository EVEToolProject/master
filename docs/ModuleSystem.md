# Module system

## Runtime lifecycle

- Use `dlopen/dlsym/dlclose`, C-linkage entry points and abstract C++ interfaces.
- Hot reload is Unload followed by Load, regardless of whether the binary has changed. Modules must actually unload.
- Release external resources during cleanup. Invalidate remaining exports before module destruction.

## Export ownership and synchronization

Derive the consumer from `ModuleFramework::ExportGroup` and override
`void cleanup() noexcept`. Pass `*this` to `manager.acquire<T>(id, version, *this)`.
Use one group per module at a time. Multiple acquisitions share a registration
until its last export is released or invalidated. An empty group can be reused.

Acquisition, cloning and interface results return `std::unique_ptr<ModuleFramework::Export<T>>`.
A null pointer means creation failed or the module returned null. A non-null
pointer can outlive the module. Test `owner && *owner` for a live export.
Calling `owner->acquire()` on an invalidated export throws `InvalidExportAccess`.
A temporarily busy module returns an empty access. Check the access before using
`access.call<&Interface::method>(args...)`. Calling through a revoked access
throws `InvalidExportAccess`. Interface methods are noexcept. Independent values
pass through directly. Interface pointers and references share the parent group.
Vectors become `std::vector<std::unique_ptr<Export<T>>>` with null positions preserved.

Exports and accesses cannot be copied or moved. Moving the owning pointer preserves
the export address. Destroying an export revokes its accesses. Keep each export
private to its consumer. Clone with `owner->createExport()` or pass another group
to `owner->createExport(consumer)`. Use `owner->split(consumer)` or
`owner->changeGroup(*destination)` to transfer a single export without live
accesses. Cross-module transfers are rejected.

An active access prevents unload from starting. With exclusive module access,
Core calls each still-live group's `cleanup()` once, without holding the registry
mutex. Detach external resources such as GTK widgets here. Cleanup may release
exports or destroy other consumers. After all callbacks, Core invalidates every
remaining export before destroying the module and closing its library. The module
owns the underlying objects. Invalidated exports never revive on reload.
Destroying a consumer also invalidates escaped exports and revokes their accesses,
without calling virtual cleanup from the base destructor.

Serialize consumer destruction with unload and synchronize operations on each
group, including cleanup and invalidation. Never destroy, reset or revoke an owner
or access during a call, including via reentrancy. Run cleanup on the consumer's
required thread. Do not wait for operations blocked by unload. Independent groups
can register concurrently while manager topology is stable.

- Serialize manager topology/discovery/lifecycle/status operations on the owning
  thread. Independent consumers may acquire exports and register groups in
  parallel while the manager topology is stable. Shutdown must precede
  destruction of consumer cleanup contexts.

## Module Discovery

The application registers its known runtime modules at startup. Loaded modules may register their own dependencies. Module IDs are unique, manually assigned nonzero uint32_t values (not hashes or display names). Registration is idempotent and does not load a module. The singleton manager maintains a persistent record for each registered ID, including missing modules, and an ordered, appendable list of search directories. Each DynamicLibrary discovers its own platform-specific filename without opening it; identity and version are read from the platform module marker during discovery; compatibility is checked before opening.

Assigned module IDs: HelloWorld = 1. IDs 0xffff0001–0xffff0003 are reserved for ModuleFramework tests.

## Versioning and Compatibility

Each module has a `Major.Minor` version. Increment Minor for every backward-compatible change. Increment Major and reset Minor to zero for incompatible changes, including ABI breaks.

Each consumer, including the main application, declares the required version of each module dependency in its code. A module is compatible if its Major matches the required Major and its Minor is greater than or equal to the required Minor.

## Implementation Layers

Implement ModuleFramework without third-party module management libraries.

Use an abstract NativeLibrary interface for OS-specific loader operations. DynamicLibrary owns the handle, discovers the file, reports errors, and exposes independent Found, Opened and NotMapped status flags. Close only releases the handle. The public DynamicLibrary::Load checks process memory by module ID before invoking its private open. Linux uses a retained ELF note declared once in the module's C++ source with MODULE_FRAMEWORK_IDENTITY(id, major, minor). The note payload contains three uint32_t values in order: ID, Major, Minor. Read the note from disk before loading. Status checks by ID independently of discovery and ignores version. Failed checks block Load. Only creation and destruction need C-linkage entry points. Separate loader namespaces, concurrent unmanaged loads and replacing the binary during Load are outside the contract. Reuse one DynamicLibrary per registered module. The singleton manager resides in the shared Core.

## GUI

- Use GTK4/gtkmm with one host application and main loop.
- Replace GTK/gtkmm inheritance with composition when migrating GUI code into modules. New GUI code must also use composition. No module may contain classes derived from GTK/gtkmm classes.
- Do not register custom GTypes referencing unloadable code.

- GTK integration uses host-owned containers: `Panel::attach(Gtk::Box&) noexcept` attaches the module-owned widget without exporting a GTK reference. Host cleanup removes the widget before releasing the export. The generic framework has no GTK-specific return-type exception.
