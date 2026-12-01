# Migration plan

Status: architecture planning; implementation is not authorized by this document alone. The organization and the two public repositories have been created. Confirm current repository contents, branches and implementation progress before acting. Keep this document updated only for verified progress or explicitly approved plan changes.

## Proposed sequence

1. Establish central agent documentation and bootstrap instructions in each repository. Preserve earlier private context and review any conflicts. Merge the central documentation before enabling dependent bootstrap files.
2. Audit the current monolithic private repository: subsystems and dependencies, CMake, GUI ownership, lifecycle and callbacks, Linux-specific code, tests, persistent data and privacy boundaries. Use its local technical notes as well as actual source. Do not assume historical plans are already implemented.
3. Propose a module list, repository layout, dependency graph, public interfaces, CMake target structure and staged extraction order; obtain user agreement. Decide which modules support runtime loading/unloading. Keep existing behavior and data compatible unless explicitly changed.
4. Implement and independently test the minimal ModuleFramework in its existing repository. Prove actual unloading and reloading of changed code, including consumer cleanup and a representative composition-based GTK module. Agree on the minimal interface and failure semantics before broad adoption.
5. Extract functional modules incrementally from the monolith into approved public repositories, checking privacy and build/test status on every step. The private repository ultimately contains the multiboxing implementation. Keep its server-specific Linux functionality separate; a standalone multiboxing GUI may be retained as agreed during detailed planning. Do not relocate all code at once.
6. Move the shared application GUI and EVETool-specific integration into the central repository after the necessary modules have been extracted; assemble optional submodules and shared targets. The precise GUI migration boundary and standalone targets must be verified during design.
7. Validate standalone Framework and functional module builds, full Linux and public Linux builds, public WSL build/run, valid module subsets, absent runtime plugins, compatibility failures, repeated unload/load and installed shared-library resolution. Native Windows is a future goal, not required for migration completion.

## Open decisions

Module boundaries and names, concrete API/ABI versioning, module ownership and threading contracts, dependency locations, logging/configuration and other shared service placement, GUI integration, private checkout and packaging, CI and detailed migration sequence. Avoid adding speculative framework features without demonstrated need.
