# Architecture

EVETool is a modular C++20 desktop toolkit for EVE Online.

- `EVEToolProject/master`: main GUI, integration and module selection. Domain services are independent of GUI views. Each functional module has its own repository, central lifecycle class and public interface.
- All functional modules are compile-time optional; selected modules are runtime optional. Disabled modules require no source checkout and expose no functionality or UI. Runtime-optional implementations must not be ordinary link dependencies; independently unloadable modules must not link each other's implementations.
- ModuleFramework is generic infrastructure, independent of EVE and GTK: `ModuleFramework::Interfaces` (INTERFACE, abstract contracts/common types) and `ModuleFramework::Core` (SHARED, implementations/base classes). Core publicly exposes Interfaces and is an ordinary dynamic dependency, not a manually loaded plugin. Link Core only when its implementations are required; use one compatible Core per process.
- Use pinned Git submodules and named CMake targets. Expose cross-module headers through `cmake/Headers.cmake` and `ModuleName::Headers` INTERFACE targets. The integration root resolves paths, includes header declarations before adding module subdirectories; modules refer to targets, never hardcoded parent/sibling paths. Standalone dependency paths are configurable. Reuse existing compatible Framework targets in integrated builds; standalone builds may use a pinned nested submodule.
- Support Linux and public WSL builds without private Multibox source or credentials. Keep Linux-specific multibox functionality isolated. Native Windows is not part of this migration.
- The Multibox GUI must work without its server: expose the Instances tab as a library and provide a minimal standalone GUI with a separate log window.
