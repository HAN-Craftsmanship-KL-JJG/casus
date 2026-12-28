# Working agreements

How the team handles commits, branches, issues, pull requests and updates.
## C++ code conventions

1. Name each file after its class, as in the course examples: Programme.hpp, Programme.cpp, ProgrammeTest.cpp.
A file without a class has the name of its function: user.cpp, userTest.cpp.

2. One .hpp and one .cpp file per class. An interface has only a .hpp file.

3. Write std:: in full. No using namespace in a header.

4. Plain [[nodiscard]] on queries. Add a reason only when ignoring the result causes a bug that the name does not show.

5. An interface has only a virtual destructor, with the clang-tidy option AllowSoleDefaultDtor.

6. Add a short "Where to put a new class" section to docs/layers.md.

## Pull requests during physical meetings
When a pull request is created with a small update which everyone already saw, it is not required to request review before merging.

## Commit messages

Use [Conventional Commits](https://www.conventionalcommits.org/): `type(scope): subject`.
Example: `docs(domain-model): add Assessment`.
Allowed types: `feat`, `fix`, `docs`, `refactor`, `test`, `perf`, `build`, `ci`, `chore`,
`style`, `revert`.
Link an issue in the footer with `Fixes #123` or `Refs #123`.

## Branches

We use [git flow](https://nvie.com/posts/a-successful-git-branching-model/) without release
branches: a release is a pull request from `develop` to `main`.

![Git flow: feature and hotfix around main and develop](../.github/git-flow.svg)

| Branch | Starts from | Merges into | Purpose |
| --- | --- | --- | --- |
| `main` | | | Released versions only, each with a version tag |
| `develop` | | | Work for the next release |
| `feature/<topic>` | `develop` | `develop` | One change, through a pull request |
| `hotfix/<topic>` | `main` | `main` and `develop` | An urgent fix |

Pull requests to `main` and `develop` need one approval and merge with a merge commit.
Git flow needs the merge commits, so `main` and `develop` keep a shared history.

## Releases

Versions follow [Semantic Versioning](https://semver.org/).

1. Set the version in `api/CMakeLists.txt`, `api/tests/rest/statusTest.cpp`,
   `api/openapi.yaml`, `documentserver/CMakeLists.txt` and `web/package.json`.
   Run `npm install` in `web/` to update `web/package-lock.json`.
   Merge the change to `develop` with a pull request.
2. Open a pull request from `develop` to `main`.
   CI reuses the images of `develop`, so a release builds nothing new.
3. After the merge to `main`, tag the merge commit: `git tag v<version>` and
   `git push origin v<version>`.
   The tag publishes a GitHub release with the PDF of the design document.

## Issues and pull requests

- Every issue gets a label: `documentation`, `enhancement` or `question`.
- A pull request names its issue with `Fixes #123`.
- Everything is in English: issues, pull requests, commit messages, code and documentation.
  The case uses Dutch terms.
  The [glossary](design/12-glossary.md#dutch-terms) gives the English name of each term.

## Dependency updates

Dependabot opens a pull request to `develop` each week when new versions exist.
Its settings are in `.github/dependabot.yml`.

| Kind | Where |
| --- | --- |
| GitHub Actions | `.github/workflows/` |
| Base images | The Dockerfiles in `api/`, `documentserver/` and `web/` |
| Container images | The Compose files in the root and in `infra/` |
| npm packages | `web/` |
| vcpkg packages | `builtin-baseline` in the two `vcpkg.json` files |

Review these pull requests like any other: the build must pass.
Dependabot skips the major versions under `ignore` in its settings, so update those by hand.
The two `vcpkg.json` files must stay equal, so both programs share the build cache of the libraries.
