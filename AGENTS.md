# EVETool — Agent instructions

Applies to all EVETool repositories. Read the approved central `AGENTS.md` from `EVEToolProject/master@master` and the target repository's local instructions. Read only relevant documents from the same central commit:

- Architecture, dependencies, CMake: [Architecture](docs/Architecture.md).
- Module system, lifecycle and GTK/gtkmm: [Module system](docs/ModuleSystem.md); also [Architecture](docs/Architecture.md) for framework targets and dependencies.
- Repository initialization or agent instruction synchronization: [evetool-agent-setup](skills/evetool-agent-setup/SKILL.md).

If central instructions are unavailable, do not modify project repositories.

- Modify files only when asked. Use feature branches; every repository's primary branch is `master`. No direct commits to established master; authorized initial commits to empty repositories are allowed. Commit/push only as authorized by the task. Merge only with explicit approval. Do not rewrite unrelated history without approval.
- Integrate feature branches into `master` only with an explicit two-parent merge commit (`git merge --no-ff <feature-branch>` or GitHub **Create a merge commit**). Do not use squash, rebase-and-merge, or fast-forward integration into `master`. Preserve the original feature commits and ancestry; each completed feature integration appears as one merge commit in the first-parent history of `master`. Use `git log --first-parent --oneline master` for the mainline history and `git log --graph --oneline --all` for the full history.
- Never publish private multibox code, history or confidential configuration or change private repository visibility without approval.
- Communicate in Ukrainian unless asked otherwise; write shared technical documentation in English.

The coding style below is intentionally duplicated in every repository's AGENTS.md and in [CodingStyle.md](docs/CodingStyle.md). Keep all copies identical.

## Mandatory C++ coding style

- Always use explicit `this->` when accessing non-static data members or calling non-static member functions of the current object, including inherited members. Qualify static members with their class name.
- Do not use member-specific naming prefixes or suffixes (e.g. `m_`, leading or trailing underscores). Explicit `this->` makes them redundant.
- Use fully namespace-qualified names, even inside the declaring namespace. Never use `using namespace` or using declarations. The only permitted use of `using` is a type alias that gives a descriptive, domain-specific name to an instantiated standard-library template container (e.g. `using CharacterIds = std::vector<CharacterId>;`); never use aliases merely to shorten qualified names. Long names and lines caused by qualification are not style defects; address the underlying architecture separately if needed.
- All new code must follow these rules, even in nonconforming legacy classes or modules. Existing code may be corrected opportunistically, but do not spend time or tokens on style-only rewrites unless explicitly requested, including during migration. Existing identifiers may be referenced without renaming them.
- No new `friend`, `throw` or exception-based behavior without explicit approval of each use, including potential exception call sites.
