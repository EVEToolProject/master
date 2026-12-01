# Module system

## Runtime lifecycle

- Use `dlopen/dlsym/dlclose`, C-linkage entry points and abstract C++ interfaces.
- Hot reload is Unload followed by Load, regardless of whether the binary has changed. Modules must actually unload.
- Every exported object reference must be tracked through a managed container with a consumer-provided cleanup callback. Invoke these callbacks before unloading. Remaining references or active calls prevent unloading.

## Module Discovery

Discover modules by scanning a predefined directory and additional directories specified in an optional configuration file. Expose module identity and version through a C-linkage metadata entry point.

## Versioning and Compatibility

Each module has a `Major.Minor` version. Increment Minor for every backward-compatible change. Increment Major and reset Minor to zero for incompatible changes, including ABI breaks.

Each consumer, including the main application, declares the required version of each module dependency in its code. A module is compatible if its Major matches the required Major and its Minor is greater than or equal to the required Minor.

## Implementation Layers

Implement ModuleFramework without third-party module management libraries.

Separate OS-specific operations from platform-independent module management logic. Keep platform-specific code isolated behind a common abstraction.

## GUI

- Use GTK4/gtkmm with one host application and main loop.
- Replace GTK/gtkmm inheritance with composition when migrating GUI code into modules. New GUI code must also use composition. No module may contain classes derived from GTK/gtkmm classes.
- Do not register custom GTypes referencing unloadable code.
