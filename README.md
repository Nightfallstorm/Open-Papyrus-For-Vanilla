# OpenPapyrus-Vanilla

A helper mod for [Open Papyrus](https://github.com/Nightfallstorm/OpenPapyrus) that opts Skyrim's own native Papyrus
functions (`Game.GetPlayer`, `Actor.AddSpell`, `Math.Sqrt`, ...) into its optional behavior, one function at a time.

## Why this exists

Open Papyrus is being reworked in 2.0 to be **safe and slow by default**: a script behaves slower than in vanilla Skyrim, and
anything faster or newer is something a function **opts in to**. Skyrim's natives were written for the vanilla VM, and some natives
assume specific speed/bottlenecks of the vanilla VM. The worst offenders are a native that queues its work and returns, while some
native simply require the game loop to safely do their logic. Others are harmless to speed up.

Open Papyrus cannot distinguish which is which without looking at each function, so all native logic is on the slowest speed
for compatibility.

This repo is where that investigation is done. Each vanilla native is investigated and written down (see
[Documenting a native](#documenting-a-native)), and only investigated functions can be opted in. Functions without an
investigation stay on the safe, vanilla-compatible behavior.

## Documenting a native

1. Read the game's code for the function (a decompile or the assembly).
2. Add it to its class's file, `docs/natives/<Class>/Investigation.md`, as one `### Function` section (create the folder for a new class).
3. Delete it from `UncheckedNatives` in [`src/UncheckedNatives.h`](src/UncheckedNatives.h).

Each function section has this shape, see [`Math`](docs/natives/Math/Investigation.md) for an example:

```markdown
### Floor

`int Floor(float afValue) global native`.

What it does: <what the function does, in simple words>

Tied to framerate? **No.** <one line why>

Tied to game loop? **No.** <one line why>

Requires single-threaded execution? **No.** <one line why>
```

Each of the three questions is answered **Yes**, **No**, or **Unknown** (when it could not be worked out), with a short reason:

| Question | **Yes** means | **No** means |
|---|---|---|
| Tied to framerate? | The function's work or result depends on frames: it queues its work to finish later, or scripts rely on one frame passing before or after it. Running it back to back can change what a script sees | It finishes inside the call and does not depend on a frame passing |
| Tied to game loop? | It reads or writes game state (forms, references, actors, ...), so it must run where the game's loop allows touching that state | It touches no game state |
| Requires single-threaded execution? | It must run on one particular thread, or never at the same time as others | It can run on any thread, and many at once |

Latent functions, such as `Utility.Wait` should also be documented similarly, with an explicit note of `LATENT`. 

## Faster replacements (to be determined)

Documenting a native is not the only way to speed one up. A contributor can also hook or replace a vanilla native with a
**"faster"** implementation that behaves the same for scripts, so that it can safely opt in to Open Papyrus's faster speed
tiers even though the original could not (for example, a native that has to wait for the game loop in vanilla, but whose
replacement does not).

The exact setup is **to be determined**: how a replacement is written, how it is registered, and how it opts in to a speed tier
depend on the Open Papyrus rework. Until it is defined, document the vanilla function as usual, and note in its section that a
replacement is a candidate.

## Install

OpenPapyrus-Vanilla is built for Skyrim SE, AE and VR in one DLL. Install the bundle (see below) with your mod manager.
Without Open Papyrus it has nothing to opt in to and does nothing.

```
SKSE/Plugins/OpenPapyrus-Vanilla.dll
```

Requires [SKSE](https://skse.silverlock.org/) for your runtime. Address Library requirements will be listed here once the
plugin uses game addresses.

## Building

OpenPapyrus-Vanilla builds against the latest upstream [`ng`](https://github.com/alandtse/CommonLibSSE-NG/tree/ng) branch of
CommonLibSSE-NG, with its submodules, and [vcpkg](https://github.com/microsoft/vcpkg). Copy `local-env-TEMPLATE.cmake` to
`local-env.cmake` and fill in the paths.

There is one build for every runtime (SE, AE and VR together): the runtime is chosen when the game starts, so there are no VR
and non-VR presets.

**Windows:** install Visual Studio with the "Desktop development with C++" workload (and "C++ Clang tools" for the
`clangcl` presets), then run from an *x64 Native Tools Command Prompt*:

```
cmake --preset build-relwithdebinfo-windows-msvc
cmake --build --preset relwithdebinfo-windows-msvc
```

**Linux (cross-compile):** see [linux-cross-compile](linux-cross-compile/README.md), then:

```
cmake --preset build-relwithdebinfo-linux
cmake --build --preset relwithdebinfo-linux
```

`cmake --list-presets` shows all of them (debug and release; MSVC and clang-cl on Windows, clang-cl on Linux).

**Bundle:** every build creates a zip for mod organizers:

```
build/<preset>/bundle/Open Papyrus Vanilla X.Y.Z/
├── SKSE/Plugins/OpenPapyrus-Vanilla.dll
└── SKSE/Plugins/OpenPapyrus-Vanilla.pdb
build/Open Papyrus Vanilla X.Y.Z.zip
```

The bundle and the zip are rebuilt from scratch every time.

## Layout

| Path                                       | What it is                                                                 |
|--------------------------------------------|----------------------------------------------------------------------------|
| [`src`](src)                               | The SKSE plugin                                                            |
| [`docs/natives`](docs/natives)             | One folder per native class, with its investigations                      |
| [`cmake`](cmake)                           | Version header, resource and bundle scripts                                |
| [`linux-cross-compile`](linux-cross-compile) | Toolchain and vcpkg overlay for building the Windows DLL from Linux       |

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Investigating a function is the most useful contribution and needs no C++: see
[Documenting a native](#documenting-a-native).

## License

GPL-3.0, see [LICENSE](LICENSE).
