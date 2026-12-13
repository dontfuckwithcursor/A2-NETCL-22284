# CLAUDE.md — A2 reconstruction

Context for AI agents working in this repository. Read this before changing code.

## What this project is

A **source reconstruction** of the game *A2* at **changelist 31419**
(`++A2+release-apr-2025-CL-31419`), rebuilt by reading that build's
`A2-Win64-Shipping.exe` (Unreal Engine 5.4.2, Another Axiom engine fork). The goal is
**1:1 parity**: the code here should compile to something that behaves like the
shipping binary, with the same class layouts, the same member offsets and the
same config.

This is not a normal game project. It is an *interpretation of a binary*, and
that changes what "correct" means:

- **The shipping binary is the specification.** Not your judgement, not what
  would be cleaner, not what the engine docs recommend. If the binary does
  something odd, this code does the same odd thing.
- **Offsets and layout are load-bearing.** Many headers carry comments like
  `// 0x0008` recording a member's offset in the shipping class. Reordering
  members, changing a type's size or inserting a field breaks parity even when
  it compiles.
- **Comments cite addresses.** `0x1446E89B0` style references point at the
  function or global in the shipping image. They are evidence, not decoration;
  keep them attached to what they describe.

Files reconstructed from the binary carry a `// @reconstructed` header.

## The deviation rule

Sometimes the reconstruction *must* differ from shipping — usually because a
monolithic shipping build can reach something a modular editor build cannot.
Those differences are tracked, every one of them:

- `CODE_DEVIATIONS.md` — code differences
- `CONFIG_DIFFS.md` — project config differences

**Any intentional divergence is logged there, with its reason and a removal
plan, in the same change that introduces it.** An undocumented deviation is a
bug: the next person cannot tell it apart from a reconstruction mistake.

If you are about to work around a build error by changing behaviour, stop and
log it instead.

## CL 31419: what is carried, what is not

This tree was forked from the CL 22284 reconstruction. The source of truth for each file is its first line:

- `// @reconstructed` + `NOTE: CL 31419: carried ...`: every function the file owns or cites is unchanged in
  31419. That was established by the offline function diff (`C:/RE/A2_31419/funcmap`), which matches 22284
  and 31419 functions by name anchors, call graph and semantic fingerprints. Addresses are already rewritten
  to 31419.
- `// @wip (CL 31419 delta ...)`: the code is the 22284 version and a starting point only. Each
  `TODO(ida31419 <31419 address>)` names a function that changed or has no match. Reconstruct it from the
  31419 binary (IDA DB `C:/RE/A2_31419/rebuild/A2-Win64-Shipping.i64`), then remove the TODO. Only when
  none are left does the marker go back to `@reconstructed`.
- An address with a `[22284]` suffix has no 31419 counterpart. Do not trust it against the 31419 binary.
- `TODO(31419 layout)` / `TODO(31419 merge)`: a layout assert or a hand declaration that the merge could not
  re-derive automatically.
- `#if 0 // CL 31419: the CL 22284 reconstruction below has no 31419 counterpart`: 22284 bodies whose
  UFUNCTION or type was renamed or removed. They are reference only.

The engine is still `UE_A2` (the CL 22284 fork). 31419's engine differs; see `CODE_DEVIATIONS.md` D-31419-ENGINE.

## Layout

| Path | What |
|---|---|
| `Source/A2/` | Game module: pawns, actors, game mode, VR player, replay, UI glue |
| `Source/SandboxEngine/` | The UGC sandbox: prefabs, modules, quests, Luau behaviours, gamemodes |
| `Source/AAProgression/` | Progression and quest state |
| `Source/NetVars/` | Replicated variable system with its own JSON encoding |
| `Source/Luau/` | Luau scripting bridge (`UnrealLuaBridge`) |
| `Source/AAItems/`, `Source/NetConfig/`, `Source/A2Async/` | Items, net config and async helpers (new since 22284) |
| `Source/AAFileWatcher/`, `Source/AALevelEditor_Minimal/` | Support modules |
| `Plugins/AxCore/` | Shipping `Engine/Plugins/AxCore` (core utilities) |
| `SharedPlugins/AxImGui/`, `AxMass/`, `AxOnline/`, `OculusUtils/`, `OnlineSubsystemMothership/` | Shipping `SharedPlugins` game code (AxImGui = old A2ImGui, AxMass = old AAMass) |
| `SharedPlugins/UnrealImGui/`, `Wwise/` | Third-party plugins (Wwise SDK `ThirdParty/` is gitignored, supply it locally) |
| `SharedPlugins/MetaXRPlatform/`, `VivoxCore/` | Reflection stand-ins for vendor SDK plugins (`CODE_DEVIATIONS.md` D-31419-STANDIN-PLUGINS) |
| `Source/ThirdParty/LuauLib/` | Vendored Luau — upstream code, do not reformat |
| `Plugins/A2Stubs/` | Stand-ins not yet reconstructed (A2EngineFork, StandinActor, MetaXRHaptics, SimplygonUObjects) |
| `Plugins/A2InstancedRendering/`, `A2Rendering/`, `A2Shaders/` | Renderer-side reconstruction |
| `Plugins/A2DevTools/`, `A2ViewerAids/`, `A2ForkCompat/` | Tooling, not shipping code |
| `Config/` | Project `.ini`, kept byte-identical to shipping except as logged |

## Build

Needs the **custom engine fork**, not a stock Epic Launcher engine:
`EngineAssociation` is `{148A3847-462B-4395-816E-F0B3B628A86B}`. Several entries
in `CODE_DEVIATIONS.md` exist precisely because symbols the shipping monolithic
build inlines are not `ENGINE_API`-exported in a modular editor build — against
a stock engine they will not link.

`Content/` is **not in this repo**: roughly 7 GB of cooked, unversioned shipping
packages, extracted from the shipping build rather than authored here. The
editor is configured to load cooked data directly (`CODE_DEVIATIONS.md` D1).
Without `Content/` the project opens to an empty world.

Target: `A2Editor`.

## Things that will bite you

- **Do not "fix" line endings.** `.gitattributes` sets `* -text` on purpose.
  Config parity is checked by byte comparison; an autocrlf checkout fails it
  silently. Do not add a normalisation pass.
- **Do not reformat `Source/ThirdParty/LuauLib/`.** It is vendored upstream code.
- **Do not reorder class members** to satisfy a linter or tidy a header.
- **Do not flip gameplay or auth flags in `Config/`.** `DefaultGame.ini` ships
  with `MothershipAuthEnabled=True` and `IsDevMode=False`; those are shipping
  values, not defaults to adjust.
- **Credentials in `Config/DefaultEngine.ini` are redacted** (`<REDACTED>`). The
  `SecurityToken` and BugSplat secret (the 31419 config has no EOS secrets) belonged to the
  publisher and were removed before this repo went public. Do not restore them,
  do not commit replacements, and do not treat the redaction as a bug.
- `.bak` files next to real sources are historical snapshots, not build inputs.

## Conventions

- Reconstructed code: `// @reconstructed` header, shipping address cited where known.
- One module per concern; module names match the shipping module names.
- Prefer reproducing shipping structure over clean abstraction. Clarity is good;
  restructuring that loses the correspondence to the binary is not.
