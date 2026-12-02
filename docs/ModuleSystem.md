# Module system

## Runtime lifecycle

- Use `dlopen/dlsym/dlclose`, C-linkage entry points and abstract C++ interfaces.
- Hot reload is Unload followed by Load, regardless of whether the binary has changed. Modules must actually unload.
- Every exported object reference must be tracked through a managed container with a consumer-provided cleanup callback. Invoke these callbacks before unloading. Remaining references or active calls prevent unloading.

## Module Discovery

The application registers its known runtime modules at startup. Loaded modules may register their own dependencies. Registration is idempotent and does not load a module. The singleton manager maintains a persistent record for each registered ID, including missing modules, and an ordered, appendable list of search directories. Each DynamicLibrary discovers its own platform-specific filename without opening it; metadata identity and version are checked on load.

## Versioning and Compatibility

Each module has a `Major.Minor` version. Increment Minor for every backward-compatible change. Increment Major and reset Minor to zero for incompatible changes, including ABI breaks.

Each consumer, including the main application, declares the required version of each module dependency in its code. A module is compatible if its Major matches the required Major and its Minor is greater than or equal to the required Minor.

## Implementation Layers

Implement ModuleFramework without third-party module management libraries.

Use an abstract NativeLibrary interface for OS-specific loader operations. DynamicLibrary owns the handle, discovers the file, reports errors, and exposes independent Found, Opened and NotMapped status flags. Close only releases the handle. Discovery resolves a canonical absolute path for loading; status compares its basename against the loader's current object names. Retain the previous path until its filename is confirmed unmapped. The manager blocks opening if a matching name is mapped or the check fails, and reports check errors separately. Managed symlinks are supported; duplicate basenames conservatively block loading. External loads under different names or in separate loader namespaces are outside the contract. Reuse one DynamicLibrary per registered module. The singleton manager resides in the shared Core.

## GUI

- Use GTK4/gtkmm with one host application and main loop.
- Replace GTK/gtkmm inheritance with composition when migrating GUI code into modules. New GUI code must also use composition. No module may contain classes derived from GTK/gtkmm classes.
- Do not register custom GTypes referencing unloadable code.
