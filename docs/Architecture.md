# Architecture

## Approved direction

The central EVETool application provides the main GUI, application-specific integration and services, build configuration, packaging, and selection of modules. Functional implementations belong to their respective repositories. Each module exposes a central class responsible for its own lifecycle and a clear public interface. Shared module infrastructure belongs in ModuleFramework; it must not depend on EVETool or domain-specific modules.

Every functional module is optional at compile time. Selected functional modules are also runtime optional. A configuration must satisfy the selected modules' required dependencies; unsupported combinations should be rejected or explicitly diagnosed. Disabling a module removes its functionality and UI and must not require its source or private dependencies. ModuleFramework is foundational infrastructure, not necessarily optional.

Modules may depend on one another through documented interfaces and CMake targets; avoid cyclic dependencies and knowledge of another repository's internal layout. Runtime-optional modules must not become required dynamic-link dependencies of the executable or required libraries. Modules that need to be independently unloadable must not have hard dynamic-link dependencies on each other's implementations. Use C++ virtual interfaces and stable contracts to access their functionality. The central application's integration logic decides what is loaded and which services are exposed; ModuleFramework supplies generic loading and lifetime mechanisms.

Modules and the central application use compatible toolchains, standard libraries and ABI settings. C linkage for factory entry points does not make C++ interfaces universally binary compatible.

## Not yet decided

The complete module list, dependency graph, interface names, location of application services (including logging and configuration), detailed UI integration and package layout require source audit and user approval. Do not invent a large plugin framework, a generic service bus, automatic cascade reload or state migration without a demonstrated requirement. See [ModuleFramework](ModuleFramework.md), [Module lifecycle](ModuleLifecycle.md) and [Migration plan](MigrationPlan.md).
