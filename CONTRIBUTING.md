# Contributing to OpenPapyrus-Vanilla

> **Want to help without writing C++? Investigate a native function.** Pick one from [`src/UncheckedNatives.h`](src/UncheckedNatives.h)
> and document it as described in [Documenting a native](README.md#documenting-a-native). The rest of this document is for C++ changes.

This repo is the vanilla side of [Open Papyrus](https://github.com/Nightfallstorm/OpenPapyrus): it decides, one native
function at a time, which of Skyrim's natives may opt in to Open Papyrus's faster behavior. Every opt-in needs a documented
investigation first. See the [README](README.md) for the full picture.

## Repository layout

| Path                                         | What it is                                                         |
|----------------------------------------------|--------------------------------------------------------------------|
| [`src`](src)                                 | The SKSE plugin (`OpenPapyrus-Vanilla.dll`)                        |
| [`docs/natives`](docs/natives)               | One folder per native class, with its investigations               |
| [`cmake`](cmake)                             | Version header and resource templates, the bundle script           |
| [`linux-cross-compile`](linux-cross-compile) | Toolchain and vcpkg overlay for building from Linux                |

## Development workflow

### Commit messages

This project uses [Conventional Commits](https://www.conventionalcommits.org/). Nothing enforces it yet, but history is
kept readable by it.

**Commit format:** `<type>(<scope>): <subject>`, with the scope optional.

| Type       | Use for                                                            |
|------------|--------------------------------------------------------------------|
| `feat`     | A new opt-in, or a new capability of the plugin                    |
| `fix`      | A bug fix, or a correction to an investigation that was wrong      |
| `docs`     | Documentation, including new or updated investigations             |
| `refactor` | Restructuring with no behavior change                              |
| `build`    | Build system, presets, dependencies                                |
| `chore`    | Version bumps and other housekeeping (`chore: 0.2.0`)              |
| `revert`   | Reverting an earlier commit                                        |

**Examples:**

```
docs(natives): investigate Actor.AddSpell
feat: opt Math.Sqrt into the fast path
fix(natives): correct the thread finding for Game.GetForm
```

Put the *why* in the commit body when it is not obvious. For an investigation, include the address you read.

### Pull request workflow

1. **Fork and branch** from `main`
2. **Make changes** and commit using the format above
3. **Update docs** that the change touches (see [Documentation](#documentation))
4. **Open a pull request** against `main` that says what changed, what you compared it against, and how you tested it
5. **Squash merge**: the squashed commit title should follow the commit format

### Versioning

Versions are bumped by hand, in a separate commit: change `set(VERSION x.y.z)` in [`CMakeLists.txt`](CMakeLists.txt)
and commit it as `chore: x.y.z`. Contributors do not need to bump the version in their pull requests; the maintainer does
it when cutting a release.

## Code style

- Follow [`.clang-format`](.clang-format) and [`.editorconfig`](.editorconfig)
- The project is C++20
- Use `LF` line endings. `.gitattributes` normalizes them
- Match the names, structure and comment style of the code around you
- Comments explain the *why*, not the *how*. If something is non-obvious to the next person, say why it is there
- `src/main.cpp` is `SKSEPluginLoad`. Add new files under `src` and regenerate the file lists:

  ```
  python ProjectGen.py
  ```

  This rewrites `cmake/headerlist.cmake` and `cmake/sourcelist.cmake` from what is under `src`

## Opting a function in

A function may be opted in only when it is documented in [`docs/natives`](docs/natives) (and no longer in `UncheckedNatives`),
and its three answers support the opt-in. The pull request links the investigation, and the opt-in is the only thing that
changes behavior.

Contributors may also hook or replace a vanilla function with a faster one that can safely opt in to Open Papyrus's faster
speed tiers. See [Faster replacements](README.md#faster-replacements-to-be-determined). The exact setup is to be determined.

How an opt-in is declared depends on the Open Papyrus rework and is not defined here yet. This file will describe it when
it is.

## Testing

There is no CI or opt-in behavior to test yet. This documentation will be updated when its setup

## Documentation

Update documentation in the same pull request as the change:

- [`docs/natives`](docs/natives): the function's section in its class's `Investigation.md`, and its removal from `UncheckedNatives`
- [`README.md`](README.md): when the plugin, the build, how a native is documented or how opt-ins work changes
- This file: when the workflow changes

## Questions?

Open an issue for questions about contributing or about a function's investigation.
