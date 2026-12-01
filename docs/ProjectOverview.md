# Project overview

EVETool is evolving from a C++20 Linux desktop multiboxing application into a modular toolkit for EVE Online. Existing functionality includes EVE SSO/ESI, accounts and characters, skill plans and tags, Data Center Planner, universe and inventory tools, and multiboxing. The exact implemented feature set must be verified in the source repository; this document does not assert that every planned feature exists.

## Goals

- Split the existing code into cohesive repositories and preserve existing functionality.
- Support independent development, tests and configurable integrated builds.
- Separate Linux-only multiboxing from general EVE tools; support a public Linux and WSL build without it. Native Windows is a future possibility, not a current migration deliverable.
- Keep multiboxing private and publish only approved public components.
- Support runtime loading and unloading of selected functional modules, including genuine hot reload by Unload followed by Load.

## Repository layout

| Repository | Role | Status at initial documentation |
|---|---|---|
| [EVEToolProject/master](https://github.com/EVEToolProject/master) | Public central application and integration repository | Created; initial architecture documentation prepared |
| [EVEToolProject/ModuleFramework](https://github.com/EVEToolProject/ModuleFramework) | Public shared module infrastructure | Created; implementation not yet started |
| Existing private multiboxing repository on the owner's personal account | Current monolithic source; future private functional module | Existing implementation |
| Future repositories in EVEToolProject | Public functional modules and shared libraries | Names and boundaries to be determined |

The central repository is literally named `master`; its default branch is also `master`. The legacy standalone EVETool repository is not the planned central repository. The private repository's detailed subsystem notes stay private.
