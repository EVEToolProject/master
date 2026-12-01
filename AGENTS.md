# EVETool — Agent instructions

Applies to all EVETool repositories. Read the approved central `AGENTS.md` from `EVEToolProject/master@master` and the target repository's local instructions. Read only relevant documents from the same central commit:

- Architecture, dependencies, CMake: [Architecture](docs/Architecture.md).
- Runtime modules, framework, unloading: [Architecture](docs/Architecture.md) and [Module lifecycle](docs/ModuleLifecycle.md).
- GTK/gtkmm: [GUI](docs/GuiConventions.md); also lifecycle for reloadable GUI.
- Repository extraction: [Migration](docs/MigrationPlan.md).

If central instructions are unavailable, do not modify project repositories.

- Modify files only when asked. Use feature branches; every repository's primary branch is `master`. No direct commits to established master; authorized initial commits to empty repositories are allowed. Commit/push only as authorized by the task. Merge only with explicit approval, always squash. Do not rewrite unrelated history without approval.
- Never publish private multibox code, history or confidential configuration or change private repository visibility without approval.
- No new `friend`, `throw` or exception-based behavior without explicit approval of each use, including potential exception call sites.
- Communicate in Ukrainian unless asked otherwise; write shared technical documentation in English.
