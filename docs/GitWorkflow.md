# Git workflow and publication

- Every EVETool repository, public or private, uses `master` as its initial and default branch. Do not rename it to `main` or substitute another primary-branch name. CI/scripts/documentation follow the same convention.
- Do not commit directly to an established `master`. An authorized initial commit in an empty repository is an exception. Do work on a dedicated feature branch based on the agreed base; do not overwrite unrelated branches or history.
- Modify source/files only when asked. Commit and push requested changes to the agreed feature branch when authorized by the task; ask/report if authorization or access is unclear. Never merge into `master` without explicit user approval. Approved merges are squash merges. Never force-push or rewrite unrelated history without explicit permission.
- Keep repositories and pinned submodule commits consistent. Verify changes, build/test where feasible, and report exact branch/commit and any untested work. Do not merge bootstrap instructions before their central documentation is available on approved `master`.
- Public code extraction must not publish private multiboxing implementation, private Git history, secrets, tokens, personal data or confidential configuration. Review files and history before publication. Never change the private repository's visibility without explicit authorization. Preserve private repository-specific documentation privately.

When an explicitly approved architecture change affects central documentation, propose/update the relevant central docs on a feature branch as part of the work. Until approved and merged, do not treat speculative changes as established project-wide policy.
