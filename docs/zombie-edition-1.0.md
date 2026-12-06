# Half-Life: Zombie Edition 1.0

Zombie Edition 1.0 is the first full release of the mod, three weeks after
the [open beta](zombie-edition.md): ModDB added it on 21 November 2008. It
ships the same two VC6 DLLs, `dlls/hl.dll` and `cl_dlls/client.dll`, built
from the same tree and with the same PDB as the open beta's. The 1.01 hotfix
has other DLLs, which 1.1 ships unchanged; they have [their own
page](zombie-edition-1.01.md).

The branch [`hlze_1.0.0`](../../../tree/hlze_1.0.0) holds the reconstructed
source of both. It is [`hlze_beta`](../../../tree/hlze_beta) at `8539a74`
plus thirteen commits: `d843559`, the 1.0 code, `597ff8c`, the stand-ins
that place 1.0's objects (`// sic`), `9fe6b74`, retail's form of the
long jump's scream test, and ten client commits from `ecbd952` to
`6e3699c` ([How far it got](#how-far-it-got)), 29 commits after the tag
`v2.1` in all. This page describes `6e3699c`, the head of the branch, and
only what differs from the open beta; the rest is on [the open beta's
page](zombie-edition.md).

## Status

Both DLLs rebuild byte for byte. The client's identity rests on stand-ins
fitted by search to the copies of identical functions LINK keeps, on Wine's
builtin runtime ([The client's stand-ins](#the-clients-stand-ins)).

| | Server | Client |
|---|---|---|
| File in the mod folder | `dlls/hl.dll` | `cl_dlls/client.dll` |
| Size | 1,093,687 bytes | 417,792 bytes |
| Linked (PE time stamp, UTC) | 2008-11-21 17:01:44 | 2008-11-20 14:53:07 |
| Project | `dlls/hl.dsp`, "hl - Win32 Profile" | `cl_dll/cl_dll.dsp`, "cl_dll - Win32 Release" |
| Retail SHA-256 | `5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1` | `31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7` |
| Rebuilt SHA-256 | `5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1` | `31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7` |
| Result | **identical** | **identical** |
| First identical at | `9fe6b74` | `6e3699c` |

Verified with release builds, by SHA-256 and `cmp`: the server on
2026-12-02 (`9fe6b74`), the client on 2026-12-06 (`6e3699c`, from a fresh
clone of the branch).

## What changed from the open beta

Retail's 1.0 DLLs, compared with the open beta's function by function:

- **Gone:** the satchel charge and the tripmine (`satchel.cpp`,
  `tripmine.cpp`, their cvars, skill data, precaches and every use). The
  server has 103 sources instead of 105 and exports 518 names instead of
  528. `CSatchel`'s class and save table in `weapons.cpp` are still built.
- **The player:** `CBasePlayer` grows to 0x838 bytes and saves five more
  fields (`OldHealth`, `ThrowStrength`, `flShieldTime`, `bShieldOn`,
  `bCanGalluc`; names and types from retail's save table), and three user
  messages are new (`Stealth`, `Crosshr`, `Abil`). The claws take the
  weapon ids the two weapons freed.
- **Play:** the Crasher's shield replaces the claws' leap; the acid throw
  charges; regeneration, baby crab and resurrection gauges; zombification
  in 10 seconds instead of 30, with `ze_galluc` to turn its images off;
  other mutation prices; zombies that wake to an enemy, drop their grenade
  and take damage as plain monsters; armed barneys and scientists that aim
  from the model's attachments and eject shells on an animation event;
  scientists that kick; alien military on the players' side; far fewer
  console messages.
- **The client:** the headcrab's health gauge, the stealth and supervision
  screens, the acid throw's sight and the ability gauges, the weapon list
  under the crosshair, prices in the upgrade descriptions, and a buy key
  that closes an open panel.
- **The build:** the client is compiled without precompiled headers (no
  `/YX` in its Release configuration): retail 1.0 has every object's header
  inline functions ahead of the file's own, which VC6 does only without
  them. The open beta's client was built with them.

`d843559`'s commit message lists each change.

## The retail files

The retail DLLs are not in this repository. They come from 1.0's archive on
ModDB:

- Page: <https://www.moddb.com/mods/half-life-zombie-edition/downloads/half-life-zombie-edition-10>.
- File: `ZombieEdition.zip`, 37,021,022 bytes, SHA-256
  `c84b19584e36cea2fab3e51c280405c4b7793e6908da189bfeb0aae036d94e19`
  (ModDB lists its MD5, `26621053df0842d0c9ba7a30c7f1fc02`).

ModDB answers scripted downloads with a browser check, so fetch it with a
browser. `bsdtar -xf ZombieEdition.zip` (or any unzip) gives 229 files in
22 folders, all in the mod folder `zombie/`. The two DLLs are:

| Entry | Size | Date in the archive | SHA-256 |
|---|---|---|---|
| `zombie/dlls/hl.dll` | 1,093,687 | 2008-11-21 23:01:46 | `5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1` |
| `zombie/cl_dlls/client.dll` | 417,792 | 2008-11-20 20:53:08 | `31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7` |

As in the open beta's archive, the dates are about six hours later than
the link times in UTC (ZIP stores them to two seconds). `zombie/liblist.gam`
says `version "1.0"` and `startmap "zem1.bsp"`; the rest is the open beta's.

## Rebuilding

What you need is the open beta's list ([What you
need](zombie-edition.md#what-you-need)), with a checkout of `hlze_1.0.0`.
From a checkout of `main`:

```sh
git worktree add ../zombie-1.0 hlze_1.0.0    # or: git clone -b hlze_1.0.0 <repo> zombie-1.0
RETAIL=/path/to/zombie VC_TOOLCHAINS=/path/to/toolchains \
    tools/release/zombie-edition.sh 1.0 ../zombie-1.0 ../zombie-1.0-build
```

The first argument picks the release (`beta`, `1.0` or `1.01`); the rest is
as for the open beta. The script does the same steps with 1.0's values:

- **Server:** the tree at `E:\SIERRA\SDKNew` again, a full build of 103
  sources (100 C++, 3 C), the link that creates `hl.pdb` at
  2008-03-29 12:09:03 UTC, and 1,126 more links at 2008-11-21 17:01:44 UTC
  for the PDB's age, 1,127. Retail 1.0's PDB is the open beta's file
  (same path and signature) with 89 more links; how they were spread over
  the three weeks is not known, and only the count reaches the image.
  Nine files build their own `.pch`: the open beta's seven, `barney.cpp`
  and `combat.cpp` ([Stand-ins](#the-stand-ins)).
- **Server runtime:** the server's build runs on Wine's builtin
  `msvcrt.dll` (`VC6_CRT=wine`), not the CD's. LINK orders the thunks
  inside each import list with the runtime's `qsort`, and only Wine's order
  is retail 1.0's: on the CD's runtime `CreateDirectoryA` and `TlsGetValue`
  trade places in KERNEL32's list. The open beta's import lists already
  pointed that way ([What is left](zombie-edition.md#what-is-left) there).
  Which runtime retail's linker ran on is not known; Wine's builtin is a
  stand-in, as for Survive in Catacombs 2.
- **Client:** a full build of 60 sources without `/YX`, LINK at
  2008-11-20 14:53:07 UTC, on Wine's builtin `msvcrt.dll` like the server
  (`VC6_CRT=wine`). LINK sorts the functions it folds with `qsort` too, and
  the client's stand-ins were fitted under Wine's sort; on the CD's runtime
  245,292 bytes differ. Retail 1.0's import lists point to the same kind of
  runtime ([the open beta's page](zombie-edition.md#what-is-left)).

The server takes about 15 minutes on our machine, most of it the
links. Expected output: `identical to retail` for both, `cmp` reporting
`no difference` twice, and exit code 0.

[Building without the stand-ins](zombie-edition.md#building-without-the-stand-ins)
works the same way: `HLZE_NO_SIC` leaves out the open beta's stand-ins and
1.0's. Such a
build moves both DLLs further from retail: the server's `.text` grows by
48 bytes and the client's by 96, and the client's `.reloc` has a virtual
size of 0x8e6c instead of 0x8eae. The two `/Fp` options of `597ff8c` stay,
like the open beta's seven.

## What in the source is not known from retail

The open beta's page lists [what its source chose](zombie-edition.md#what-in-the-source-is-not-known-from-retail);
it all still applies. 1.0 adds:

### The stand-ins

Commit `597ff8c`, all under `#ifndef HLZE_NO_SIC` except the two `/Fp`
options. Nothing calls the functions and nothing reads the data:

| Where | What | Why |
|---|---|---|
| `cbase.h` | `HLZE_CBaseStandIn` 70 blocks instead of 110 (55 to 75 work) | `buttons.obj` emits `CBaseButton::ObjectCaps` before `CEnvSpark::KeyValue` |
| `cbase.h` | `HLZE_EntityStandIn`, 20 empty blocks before `CBaseEntity` (20 or 21 work), and 30 prototypes | places `CBaseEntity`'s inline functions in `aflock.obj`, the file that creates the `.pch`; the prototypes keep the symbol count modulo 64 |
| `buttons.cpp`, `client.cpp`, `effects.cpp` | an unused inline after the `#include`s (20, 7 and 3 blocks; 8 to 36, 5 to 9, 2 or 3 work), each with 30 prototypes | the same text moves the header inlines of the other files with their own `.pch` |
| `effects.h` | `HLZE_EffectsStandIn`, 10 statements before `CSprite` (8 to 13 work) | `effects.obj`'s header inlines |
| `player.h` | `HLZE_PlayerStandIn`, 6 statements before `CBasePlayer` (3 to 10 work) | `CBasePlayer`'s header inlines in `client.obj` |
| `hl.dsp`, `barney.cpp`, `combat.cpp` | an own `.pch` (`/Fp`) and an unused inline of 640 and 320 empty blocks (400 and 160 or more work) | `CTalkMonster::FriendNumber` and `CGib::ObjectCaps`, which retail emits where VC6's cursor stood |
| `headcrab.cpp` | 17 dead `int` locals in `CHeadCrab::LeapTouch` (15 to 19 work) | the inliner budget behind retail's `Vector` calls; four of the open beta's `ALERT`s under `if ( 0 )` would do the same, and which text 1.0 had is not known |
| `player.cpp` | `g_iUnusedPlayerBss` | the 4 bytes of zero-initialised data retail's `player.obj` has after `g_iHeadShot`; `skill.obj`'s data and the C runtime's common block follow at retail's places |
| `cl_dll/hlze_vgui_zepanel.cpp` (in `vgui_TeamFortressViewport.cpp` since `45f3b5e`) | two free inline sites in `__MsgFunc_T1Chckd` instead of three | its code |

`597ff8c` also gave `cl_dll/util.cpp`'s `HLZE_UtilStandIn` other copy
lines for the client's `.reloc` virtual size; `6e3699c` replaced it.

### The client's stand-ins

Commit `6e3699c`, all under `#ifndef HLZE_NO_SIC`. LINK 6 sorts every code
COMDAT, dead ones included, by size and relocation count with the C
runtime's `qsort`, and of each group of identical functions keeps the first
live copy in that order. `qsort` is not stable, so the kept copy depends on
every entry of the array, also on dead code that retail had and that the
image doesn't show. A model of the sort under Wine's `qsort`, with the
groups taken from our build and the kept copies from retail's image (61 of
them, among them the order of `ammo.obj`'s `Dar<T>` methods), found these
entries:

| Where | What |
|---|---|
| `StudioModelRenderer.cpp` (2), `train.cpp`, `parsemsg.cpp` (3), `vgui_ScorePanel.cpp`, `message.cpp`, `vgui_ControlConfigPanel.cpp`, `saytext.cpp`, `hl/hl_baseentity.cpp`, `vgui_TeamFortressViewport.cpp` | `HLZE_DeadStandIn01` to `12`: dead functions of 16 to 816 bytes with 0 to 40 relocations, bodies of calls to themselves and of absolute fixups (33 between them) |
| `hl/hl_baseentity.cpp` | `CBaseEntity::IsInWorld`, `CBasePlayer::FBecomeProne` and `CBasePlayerWeapon::IsUseable` before `EMIT_SOUND_DYN`; their copies fold away, only their place in the array counts |

The 33 absolute fixups are retail's `.reloc` virtual size: LINK sets it
before it drops dead functions. The sizes, counts and places are a
solution, not evidence of retail's dead code; others may exist.

### Client source choices

The ten client commits also chose, from retail's layout, text the image
gives only in part:

- `vgui_TeamFortressViewport.cpp`: the buy panel's code moved there, and
  `hlze_vgui_zepanel.cpp` stays as an empty file, for retail's single
  object and its Rich header's 68 C++ objects (`45f3b5e`).
- the same file: `g_iZeHotkey`, `g_pZeMenuLabel`, `g_iZeUpgrade`,
  `g_pZeMenu` and `g_iZeClass`, names whose hashes give retail's `.bss`
  order; retail's names are not known (`f3d287b`).
- `hud.h`: `ZEMenu_HookMessages`' prototype, which keeps
  `CClassMenuPanel`'s constructor's registers once `CHudZEMenu`'s
  `VidInit` and `Reset` are out of line; any one more declaration would do
  (`285b441`).
- `StudioModelRenderer.cpp`: the `STUDIO_LX` test without braces, for
  `viewmatrix`'s scope number (`65ef6f2`).

`d843559` drops three of the open beta's stand-ins that 1.0's build no
longer needs: the two in `ammo.cpp` and `vgui_TeamFortressViewport.cpp`,
which worked against the precompiled header, and the `?:` reads in
`LeapTouch`, which the one-statement direction sum replaces. SDK 2.1's
`Game_GetOrientation`, which the open beta's client left out, is back.

### `// sic` lines that keep retail's behaviour

Besides the open beta's typo (`"Swtich to OpenGL mode"`, now in two places
of `hud_redraw.cpp`), 1.0's code keeps five things retail does that look
like mistakes:

- `cl_dll/health.h`: `m_hSpriteFilled`, which `Draw` fills the headcrab's
  gauge with and nothing loads;
- `dlls/barney.cpp`: the M16 works out a shell velocity and fires nothing,
  and the shotgun starts from `vecShootOrigin`, which is never set;
- `dlls/player.cpp`, `dlls/zombie.cpp`: a `Classify()` and a
  `GetBodygroup()` whose results are not used.

## How far it got

1.0's code was ported from the open beta's reconstruction function by
function, against retail 1.0 (2026-12-01). The branch has it as three
commits:

| Commit | Server: game functions matching | Client | Server: bytes differing | Client: bytes differing |
|---|---|---|---|---|
| `8539a74` (the open beta where this branch starts, against 1.0) | 3,361 of its 3,492 (measured on `2f54248`, the same code) | | | |
| `d843559` | 3,443 of 3,445 (not `LeapTouch`, `Jump`); 3,436 with `HLZE_NO_SIC` | all but `__MsgFunc_T1Chckd` | 552,220 | 262,958 |
| `597ff8c` | 3,444 of 3,445 (not `Jump`) | all | 244 | 207,848 |
| `9fe6b74` | 3,445 of 3,445 | all | 0 | 207,848 |

The client's ten commits of 2026-12-06 put its code where retail's is.
Measured with LINK on Wine's builtin `msvcrt.dll`, on which `9fe6b74`'s
client differs in 229,950 bytes:

| Commit | What | Client: bytes differing |
|---|---|---|
| `ecbd952` | `CZEPanel`'s constructor in its class | 237,857 |
| `45f3b5e` | the buy panel's code in the viewport's file | 218,306 |
| `f3d287b` | the buy panel's globals named for `.bss` order | 218,278 |
| `5da2ac3` | `cl_rollangle`, `cl_rollspeed` without `= NULL` | 218,278 |
| `65ef6f2` | the `STUDIO_LX` test without braces | 218,276 |
| `cadb759` | the buy panel prints with `pfnConsolePrint` (engine slot 30, not 40) | 218,276 |
| `4cb6de6` | the `lum` message for `GetViewModel()` (slot 52, not 51) | 218,276 |
| `6264e30` | `CHudBattery::Draw`'s number after the armour test | 218,276 |
| `285b441` | `CHudZEMenu`'s `VidInit` and `Reset` out of line | 185,169 |
| `6e3699c` | the client's stand-ins | 0 |

The counts hide the corrections whose bytes the moved code still covered.
`cadb759`, `4cb6de6` and `6264e30` were wrong engine slots and a wrong
jump the function-by-function comparison had let through: the first
three are 1-byte operand differences, the jump a 1-byte target. `4cb6de6`
changes behaviour: retail sends the `lum` message while drawing the view
model, which the engine does every frame in first person.

Two of the open beta's three unmatched functions match in 1.0:
`CBarney::FindWeapon` is the scientist's function, text and all, and
`LeapTouch` sums its spread in one statement (with the dead locals above).

**`CBasePlayer::Jump`** (`9fe6b74`, 2026-12-02) had retail's instructions
with `eax`, `ecx` and `edx` rotated in the scream block and in the copy of
the conveyor velocity. Retail tests `RANDOM_LONG( 0, 3 )` first and plays
`leap1.wav` in two places: when the number is not zero, and when it is
but the scream's six seconds have not passed. VC6 merges the two calls
into one block, so the code has the shape of a single if/else, but it
gives registers to both copies first, and the first copy's two
temporaries move the round-robin cursor of C2's pass for late
temporaries by two ([vc6-notes](vc6-notes.md#late-temporaries-round-robin)).
No spelling of a single if/else, no declaration and no compiler switch
moves that cursor. The behaviour is the same either way.

The open beta has the same `Jump` and `LeapTouch` as retail 1.0, and both
forms went back to `hlze_beta` on 2026-12-02 (`81e3ee5`, `36b4a9b`).
There only `CBarney::FindWeapon` is left
([the open beta's page](zombie-edition.md#what-is-left)).

## What is left

Nothing for 1.0's DLLs. The client's identity rests on its stand-ins and
on Wine's `qsort` ([The client's stand-ins](#the-clients-stand-ins)); the
open beta's client still keeps other copies, and it has the four source
places `cadb759` to `285b441` corrected here. 1.01's client is identical
too since `0eabd71`, with the same corrections and stand-ins of its own
([its page](zombie-edition-1.01.md#the-clients-stand-ins)).

## Check it yourself

1. Check the archive and the retail files against [The retail
   files](#the-retail-files):

   ```sh
   sha256sum ZombieEdition.zip
   bsdtar -xf ZombieEdition.zip
   sha256sum zombie/dlls/hl.dll zombie/cl_dlls/client.dll
   ```

2. Build and compare:

   ```sh
   RETAIL=$PWD/zombie VC_TOOLCHAINS=/path/to/toolchains \
       tools/release/zombie-edition.sh 1.0 ../zombie-1.0 ../zombie-1.0-build
   echo $?
   ```

   Expected: as in [Rebuilding](#rebuilding). The server part prints a
   full build of 103 sources, link 1 of 1127 at 2008-03-29 12:09:03 UTC and
   links 2 to 1127 at 2008-11-21 17:01:44 UTC.

3. Count the differing bytes per section:

   ```sh
   cmp -l path/to/built/hl.dll zombie/dlls/hl.dll | awk '
       { o = $1 - 1
         if (o < 4096) s = "headers"; else if (o < 761856) s = ".text"
         else if (o < 880640) s = ".rdata"; else if (o < 991232) s = ".data"
         else if (o < 995328) s = ".idata"; else if (o < 1093632) s = ".reloc"
         else s = "debug record"
         n[s]++ }
       END { for (s in n) print s, n[s] }'
   cmp -l path/to/built/client.dll zombie/cl_dlls/client.dll | awk '
       { o = $1 - 1
         if (o < 4096) s = "headers"; else if (o < 270336) s = ".text"
         else if (o < 360448) s = ".rdata"; else if (o < 380928) s = ".data"
         else s = ".reloc"
         n[s]++ }
       END { for (s in n) print s, n[s] }'
   ```

   Expected: no line at all for either file. `cmp` counts from 1, hence
   `$1 - 1`; the bounds are the sections' file offsets.

4. The parts besides code:

   ```sh
   TZ=UTC objdump -p hl.dll | grep -E 'Time/Date|format NB10'
   TZ=UTC objdump -p client.dll | grep -E 'Time/Date|format NB10'
   ```

   Expected for `hl.dll`, on retail's file and on yours:

   ```
   Time/Date		Fri Nov 21 17:01:44 2008
   Time/Date stamp 		4926e978
   (format NB10 signature 5f31ee47 age 1127 pdb E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb)
   ```

   and for `client.dll` (no PDB line):

   ```
   Time/Date		Thu Nov 20 14:53:07 2008
   Time/Date stamp 		492579d3
   ```
