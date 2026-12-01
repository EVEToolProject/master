---
name: evetool-agent-setup
description: Initialize or synchronize AGENTS.md in EVEToolProject repositories and explicitly selected private EVETool modules. Use for new repository setup, agent instruction bootstrap, and coding-style synchronization.
---

# EVETool agent setup

## Source of truth

Read `AGENTS.md` and `docs/CodingStyle.md` from the same current commit of `EVEToolProject/master` branch `master`. Follow the central instructions. Never use cached style text or an unapproved feature branch as the source. If either file cannot be retrieved, stop without writing.

The canonical style block is the exact bytes of `docs/CodingStyle.md` from the line `## Mandatory C++ coding style` through EOF, including its final newline. The standalone document's outer title is not part of the block. Do not paraphrase, reformat, trim, normalize line endings, or regenerate the block.

## Setup and synchronization

1. Identify the requested target repositories and branches. For an organization-wide synchronization, enumerate all repositories in `EVEToolProject`; include private EVETool repositories outside the organization only when explicitly in scope. Do not create repositories or change visibility.
2. Inspect each target's root `AGENTS.md`. For a new file, use exactly this bootstrap followed by one blank line and the canonical style block:

   ```markdown
   Follow the approved [central AGENTS.md](https://github.com/EVEToolProject/master/blob/master/AGENTS.md) on `master` and its task-relevant documents. Keep the coding style below identical to the central style guide.
   ```

   For an existing file, preserve repository-specific instructions verbatim; update or add the central bootstrap if needed, and replace only the existing coding-style section with the canonical block. Preserve other sections. If the style boundary is ambiguous or duplicate style sections conflict, report the blocker rather than deleting unrelated text. For the central repository itself, preserve its central instructions and update only its embedded style block; never rewrite the canonical `docs/CodingStyle.md` during synchronization.
3. Construct the content mechanically from the retrieved source using byte operations or an exact string slice and concatenation, not by model transcription. Compare the inserted block byte-for-byte with the canonical block before writing. With a UTF-8 GitHub text connector, use exact string equality without normalization; where raw bytes are available, compare bytes directly. If exact copying or verification is unavailable, stop rather than claim success.
4. Follow the central Git workflow: use a requested feature branch or create a dedicated feature branch from `master`. Do not commit directly to an established `master`, merge, or rewrite unrelated history. An initial commit to an empty repository is allowed only when authorized. Do not change files outside `AGENTS.md`. If the target already matches, make no commit.
5. Read each written file back from its actual target branch and verify the exact style block, bootstrap, and preservation of unrelated instructions. Report the canonical commit, target branches, resulting commits, unchanged repositories, and any blockers. Never claim synchronization succeeded for an unverified target.
