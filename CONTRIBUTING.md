# Contributing

## License

This project is licensed under the **GNU General Public License v2** (see [LICENSE.txt](LICENSE.txt)).

- All contributions are made under GPL v2.
- `LICENSE.txt` must not be removed or modified.

## Branch model (git-flow)

| Branch      | Purpose                    | Branch from | Merge into             |
|-------------|----------------------------|-------------|------------------------|
| `master`    | Releases only              | –           | –                      |
| `develop`   | Integration of new work    | `master`    | –                      |
| `feature/*` | New features and changes   | `develop`   | `develop`              |
| `release/*` | Release preparation        | `develop`   | `master` and `develop` |
| `hotfix/*`  | Urgent fixes for a release | `master`    | `master` and `develop` |

- Never commit directly to `master`.
- Every commit on `master` is a release and gets a tag.

## Merging

- Always merge with `--no-ff` to keep the branch history visible:

  ```bash
  git merge --no-ff feature/my-feature
  ```

- Delete feature, release and hotfix branches after merging.
- No force pushes to `master` or `develop`.

## Release tags

Releases are tagged on `master` as `vX.Y.Z` (Semantic Versioning):

```bash
git tag -a v2.1.0 -m "Release 2.1.0"
```

## Commit messages

Use the [Conventional Commits](https://www.conventionalcommits.org/) style:

```
<type>: <short summary>
```

| Type     | Use for                               |
|----------|---------------------------------------|
| `feat:`  | New feature                           |
| `fix:`   | Bug fix                               |
| `docs:`  | Documentation only                    |
| `chore:` | Maintenance, build, tooling, cleanups |

Example: `fix: reconnect after network change`

## Line endings

Line endings are handled by [.gitattributes](.gitattributes): text files are stored with LF in the repository and checked out with your platform's native line endings.

- Do not convert line endings manually.
- Do not change `core.autocrlf` to work around line-ending issues.
