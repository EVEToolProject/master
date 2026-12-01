# Build system and dependencies

Use CMake named targets and Git submodules for integrated source dependency management. The central build supplies paths and adds selected modules. Module code must not hardcode paths relative to neighboring repositories; any standalone sibling dependency location should be configurable.

Public headers may be exposed using an INTERFACE target such as `OtherModule::Headers` defined in a small `cmake/Headers.cmake` file. The top-level build can include these header declarations before adding subdirectories when appropriate. A dependent module names the target, e.g. `target_link_libraries(MyModule PRIVATE OtherModule::Headers)`. Avoid dependency cycles. Target names and header-only vs linked implementation requirements must reflect the actual dependency.

## Framework dependency

The central repository includes ModuleFramework as a submodule. Modules may include a pinned nested copy for independent builds. In integrated builds, use the already supplied compatible targets, never compile a second copy of Core. In standalone builds, use a configured external copy or the pinned nested submodule if needed. Check version compatibility; do not silently use an incompatible target. A module needing only Interfaces should not be forced to link Core. Pin dependency revisions and update submodule pointers coherently.

## Optionality and platform support

All functional modules are compile-time optional; select a dependency-consistent subset. Missing unselected source trees must not cause configuration errors. Selected modules' dependencies should be checked with clear diagnostics. Public builds must configure, build and run without the private multiboxing repository, including without private credentials. Do not require an unconditional recursive checkout of private submodules. Keep private source outside public history. The exact optional private checkout mechanism is unresolved.

The first targets are Linux and public configuration under WSL. Keep Linux-specific code isolated; do not port multiboxing to Windows as part of this migration. Native Windows is a future direction. Provide working build-tree and installed runtime search paths for shared dependencies (e.g. Linux RUNPATH), correct symbol exports and consistent C++ ABI settings. Runtime-optional implementation libraries must not be required by ordinary dynamic linking.

Document build/test commands once actual targets exist. Test independent and integrated builds, disabled modules, unavailable runtime modules, and installed execution. See [Migration plan](MigrationPlan.md).
