# EVETool — Agent instructions

This repository is the authoritative source of project-wide instructions for all EVETool repositories, including private modules outside the organization.

## Mandatory initialization

Before beginning any EVETool task, retrieve the current root AGENTS.md from the `master` branch of https://github.com/EVEToolProject/master. Read the following documents at the same central commit:

- [Project overview](docs/ProjectOverview.md)
- [Architecture](docs/Architecture.md)
- [Git workflow](docs/GitWorkflow.md)

Read all applicable task-specific documents below and the target repository's local instructions. For the central repository itself, use the approved `master` instructions as the baseline; a feature branch can propose changes but is not yet the project-wide authority. Do not rely solely on cached documents or chat history. If the approved central instructions cannot be obtained, report the blocker and do not modify project repositories.

| Task | Required additional reading |
|---|---|
| Module infrastructure, public interfaces | [ModuleFramework](docs/ModuleFramework.md) |
| Load/Unload, hot reload, object ownership and callbacks | [Module lifecycle](docs/ModuleLifecycle.md), [ModuleFramework](docs/ModuleFramework.md) |
| CMake, dependencies, Git submodules, packaging, portability | [Build system](docs/BuildSystem.md) |
| GTK/gtkmm, widgets, UI integration | [GUI conventions](docs/GuiConventions.md), [Module lifecycle](docs/ModuleLifecycle.md) |
| C++ source changes | [Coding conventions](docs/CodingConventions.md) |
| Repository split, extraction or migration | [Migration plan](docs/MigrationPlan.md), all affected architecture documents |

## Non-negotiable rules

- Every repository uses `master` as its primary/default branch. No direct commits to an established `master`; use feature branches and squash merge only after explicit user authorization. An authorized initial commit to an empty repository is the exception.
- Do not publish private multiboxing code, confidential configuration or private history. Public builds must not require private repository access.
- Do not modify files unless the user requests changes. A planning document is not an implementation order. Do not silently change approved architecture or requirements.
- Do not claim tests, builds, or remote changes succeeded unless verified. Report blockers and assumptions. Respond in Ukrainian unless asked otherwise.

## Maintenance and precedence

Project-wide rules live here; local instructions supplement them and must not silently contradict them. Explicit user instructions can authorize changes to project requirements; document such changes as part of the authorized work. Code is authoritative about current implementation; approved documentation describes intended architecture. Distinguish requirements from proposals and unresolved decisions. Keep the central documentation concise, consistent, and free of private implementation details. Do not duplicate it across repositories.
