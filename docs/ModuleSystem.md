# Module system

## Runtime lifecycle

- Use `dlopen/dlsym/dlclose`, C-linkage entry points and abstract C++ interfaces.
- Hot reload is Unload followed by Load, regardless of whether the binary has changed. Modules must actually unload.
- Every exported object reference must be tracked through a managed container with a consumer-provided cleanup callback. Invoke these callbacks before unloading. Remaining references or active calls prevent unloading.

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
