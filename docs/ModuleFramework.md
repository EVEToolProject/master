# ModuleFramework

Repository: https://github.com/EVEToolProject/ModuleFramework

## Scope and targets

The framework is a small, generic C++ infrastructure library: a wrapper around native dynamic library loading/symbol lookup/closing (`dlopen`, `dlsym`, `dlclose` on Linux) plus a mechanism that tracks exported object references and requests consumer cleanup before unload. It must not contain EVE business logic, GTK-specific cleanup, or application-specific services.

| Target | Type | Purpose |
|---|---|---|
| `ModuleFramework::Interfaces` | INTERFACE | Header-only abstract interfaces and common types |
| `ModuleFramework::Core` | SHARED | Shared implementations, base classes and lifecycle infrastructure |

Core publicly exposes Interfaces. A component using only the abstract contracts links Interfaces. A component using non-inline Core implementations explicitly links Core; do not rely on incidental resolution of undefined symbols. The integrated build uses one compatible Core shared library in the process. Core is an ordinary dynamic dependency, not a hot-reloadable plugin; the OS dynamic linker loads it automatically when required. Do not add a special manual loader for Core itself.

The framework's public contracts should use ordinary C++ types without GTK or GLib types. A thin implementation wrapper around native loader APIs is the approved direction. GModule/Glib::Module were discussed as alternatives, but no switch to them is mandated. Keep platform-specific details private; Windows loader support may be added later.

## Module entry points and interfaces

Runtime modules expose C-linkage entry points for locating/creating their central object and safely destroying it. Beyond these entry points, communicate through C++ abstract virtual interfaces; do not write a C wrapper for each C++ method. Use a compatible ABI and an explicit compatibility check before invoking a new implementation. Object creation/destruction and ownership must be safe across library boundaries. Do not keep plugin-owned callable objects, RTTI-dependent data or deleters after unloading the defining library.

Specific class names, entry-point signatures, version scheme and error types remain design choices. Keep the first implementation minimal and driven by actual use cases. A shared-library wrapper, a module lifecycle/registration object and a typed exported-reference container are sufficient conceptual building blocks; a separate manager may be added if needed. See [Module lifecycle](ModuleLifecycle.md) for the required cleanup contract.
