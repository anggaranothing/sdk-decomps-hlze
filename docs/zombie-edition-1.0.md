# Half-Life: Zombie Edition 1.0

Zombie Edition 1.0 is the first full release of the mod, three weeks after
the [open beta](zombie-edition.md): ModDB added it on 21 November 2008. It
ships the same two VC6 DLLs, `dlls/hl.dll` and `cl_dlls/client.dll`, built
from the same tree and with the same PDB as the open beta's. The 1.01 hotfix
has other DLLs, which 1.1 ships unchanged; they have [their own
page](zombie-edition-1.01.md).

The branch [`hlze_1.0.0`](../../../tree/hlze_1.0.0) holds the reconstructed
source of both. It is [`hlze_beta`](../../../tree/hlze_beta) at `8539a74`
plus three commits: `d843559`, the 1.0 code, `597ff8c`, the stand-ins
that place 1.0's objects (`// sic`), and `9fe6b74`, retail's form of the
long jump's scream test, 19 commits after the tag `v2.1` in all. This
page describes `9fe6b74`, the head of the branch, and only what
differs from the open beta; the rest is on [the open beta's
page](zombie-edition.md).

## Status

The server rebuilds byte for byte; the client doesn't yet. Every function
of both compiles to retail's code. In the client, LINK keeps
other copies of identical functions than retail's link did, which moves the
code around them.

| | Server | Client |
|---|---|---|
| File in the mod folder | `dlls/hl.dll` | `cl_dlls/client.dll` |
| Size | 1,093,687 bytes | 417,792 bytes |
| Linked (PE time stamp, UTC) | 2008-11-21 17:01:44 | 2008-11-20 14:53:07 |
| Project | `dlls/hl.dsp`, "hl - Win32 Profile" | `cl_dll/cl_dll.dsp`, "cl_dll - Win32 Release" |
| Retail SHA-256 | `5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1` | `31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7` |
| Rebuilt SHA-256 | `5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1` | `79ada438f39cfcd545d3d77c70e0616cc2b386d7e475284a708f4a4874c5170c` |
| Result | **identical** | 207,848 bytes differ |
| First identical at | `9fe6b74` | not yet |

Verified on 2026-12-02 with a release build of `9fe6b74`, by SHA-256 and
`cmp`.

Equal to retail in the client: the size, the time stamp, the Rich header,
the entry point, the position of the PE header, the section sizes and the
export table. The differing bytes:

- **Client, 207,848:** 1 in the headers (the size of the relocation
  directory, 12 bytes more than retail's), 180,855 in `.text`, 1,788 in
  `.rdata`, 1,973 in `.data` and 23,231 in `.reloc`. Nearly all are
  addresses of code that sits elsewhere than in retail ([What is
  left](#what-is-left)).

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
  2008-11-20 14:53:07 UTC, on the CD's runtime like the open beta's: the
  client's stand-ins were fitted under that runtime's sort.

The server takes about 15 minutes on our machine, most of it the
links. Expected output: `identical to retail` for the server and
`differs from retail` for the client with the rebuilt SHA-256 of
[Status](#status), `cmp` reporting `no difference` and
`207848 of 417792 bytes differ`, and exit code 1.

[Building without the stand-ins](zombie-edition.md#building-without-the-stand-ins)
works the same way: `HLZE_NO_SIC` leaves out the open beta's stand-ins and
1.0's. Such a
build moves both DLLs further from retail: the server's `.text` grows by
48 bytes and the client's by 96. The two `/Fp` options of `597ff8c` stay,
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
| `cl_dll/util.cpp` | `HLZE_UtilStandIn` with other copy lines | the client's `.reloc` virtual size, retail 1.0's 0x8eae |
| `cl_dll/hlze_vgui_zepanel.cpp` | two free inline sites in `__MsgFunc_T1Chckd` instead of three | its code |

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

**The client's kept copies.** As in the open beta: every client function
compiles to retail's code, but LINK keeps other copies of identical
functions than retail's, and the code around them moves. The
1.0 port did not refit them, and they move more code than in the open
beta: 180,855 differing `.text` bytes against 103,805.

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

   Expected, in some order: no line at all for `hl.dll`, and for
   `client.dll` headers 1, `.text` 180855, `.rdata` 1788, `.data` 1973,
   `.reloc` 23231. `cmp` counts from 1, hence `$1 - 1`; the bounds are the
   sections' file offsets.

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
