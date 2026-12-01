# Coding conventions

Use modern C++ consistent with the existing C++20 codebase. Favor cohesive classes, small functions, clear ownership, RAII, const-correctness, and established local style. Do not create unnecessary abstractions or unrelated rewrites. Preserve behavior unless changes are explicitly requested. Inspect call sites, dependencies and tests before modifications.

Existing private-repository rules prohibit introducing `friend` without explicit approval for each usage and introducing `throw` or new exception-based behavior without explicit approval of the exact locations and potential call sites. Retain these restrictions in the private repository and when migrating its code. Pending a separate project-wide coding-policy decision, follow the same conservative approach for new EVETool code rather than assuming approval. Existing exceptions are not permission to add new ones.

Keep public interfaces minimal; separate contract from implementation. Use explicit ownership and error semantics across module boundaries. Handle lifetime, threads and callbacks according to [Module lifecycle](ModuleLifecycle.md); do not introduce hidden dependencies on unloadable code. GUI conventions apply to GTK/gtkmm changes.

Report verified behavior, assumptions, untested changes and blockers. Do not claim build or test success without running them. Use Ukrainian for communication with the developer unless asked otherwise. English is used for repository instructions and shared technical documentation by default.
