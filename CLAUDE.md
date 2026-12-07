# CLAUDE.md

Guidance for AI coding agents working in this repository.

## Project

- Fork of the Securepoint SSL VPN Client.
- Qt 5 / C++, Windows target (qmake projects: `client/`, `service/`, `checksum/`).
- License: GPL v2. Never remove or change `LICENSE.txt`.

## Workflow

- Follow the git-flow model described in [CONTRIBUTING.md](CONTRIBUTING.md).
- Work only on `feature/*`, `release/*` or `hotfix/*` branches.
- Never commit directly to `master` or `develop`.

## Autonomy

- Commit, merge (`--no-ff`) and push without asking.
- Stop and report only on: unexpected diffs, merge conflicts or a rejected push.
- Never force push or rewrite history.
- Stage files explicitly (no `git add -A` / `git add .`).
- Commit messages follow Conventional Commits (`feat:`, `fix:`, `chore:`, `docs:`).
- No `Co-Authored-By` lines in commit messages.

## Language

- Code, identifiers, comments and documentation in English.

## Line endings

- Handled by [.gitattributes](.gitattributes). Never convert line endings manually.

## Session start

At the start of each session run:

```bash
git status -sb
git branch -a -vv
git log --oneline --graph --all -10
```

Then report the repository state in 3-5 lines.
