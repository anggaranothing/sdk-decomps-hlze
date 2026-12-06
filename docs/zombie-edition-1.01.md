# Half-Life: Zombie Edition 1.01 and 1.1

Zombie Edition 1.01 is the hotfix ModDB added on 22 November 2008, the day
after [1.0](zombie-edition-1.0.md). It replaces both VC6 DLLs,
`dlls/hl.dll` and `cl_dlls/client.dll`, built from the same tree and with
the same PDB as 1.0's. Version 1.1 (June 2010) ships these two DLLs byte
for byte; everything it changed is maps, sounds and other assets. So one
build covers both.

The branch [`hlze_1.0.1`](../../../tree/hlze_1.0.1) holds the reconstructed
source of both. It is [`hlze_1.0.0`](../../../tree/hlze_1.0.0) at `9fe6b74`
plus six commits, in three pairs. Each pair is a code commit followed by a
`// sic` commit with the stand-ins that place the code:

- `1f205e2` and `5898170`: the 1.01 code, and the stand-in that places its
  last client function;
- `1738f2f` and `b866876`: two exports and one function that retail 1.01's
  server shows, and the stand-ins that place the server's code;
- `c9841d6` and `edf98e8`: the client's panel constructor where retail's
  object shows it, and the `.pch` states and stand-ins that place the
  client's code.

This page describes `edf98e8`, the head of the branch, and only what
differs from 1.0. The rest is on [1.0's page](zombie-edition-1.0.md) and
[the open beta's page](zombie-edition.md).

## Status

The server rebuilds identical to retail. The client doesn't yet: every
function compiles to retail's code and every object has its functions in
retail's order, but 157,218 of its 421,888 bytes differ, for 1.0's reason
([What is left](#what-is-left)).

| | Server | Client |
|---|---|---|
| File in the mod folder | `dlls/hl.dll` | `cl_dlls/client.dll` |
| Size | 1,093,687 bytes | 421,888 bytes |
| Linked (PE time stamp, UTC) | 2008-11-22 14:59:50 | 2008-11-22 11:43:50 |
| Project | `dlls/hl.dsp`, "hl - Win32 Profile" | `cl_dll/cl_dll.dsp`, "cl_dll - Win32 Release" |
| Retail SHA-256 | `0b1cbc9788f513626b3e45c5e9ca1d1bf5148f77d90665b85b868919deb506d7` | `3eac040e7096ce7b1a51fc76c4b44e1fcbb36b38135e37fea8de4d547a1e6925` |
| Rebuilt SHA-256 | the same | `818874f88f7879d970baf0dbb4c660ecd7c5e2cbadd4e2fe129174edb2dc2194` |
| Result | **identical** | 157,218 bytes differ |
| First identical at | `b866876` | not yet |

Verified on 2026-12-03 with a release build of `edf98e8`, by SHA-256 and
`cmp`.

Equal to retail in the client: the size, the time stamp, the Rich header,
the entry point, the position of the PE header and the sections' sizes in
the file. The differing bytes:

- **Client, 157,218:** 2 in the headers (the size of the relocation
  directory, 8 bytes more than retail's, and `.text`'s virtual size, 16
  bytes more), 135,869 in `.text`, 1,600 in `.rdata`, 850 in `.data` and
  18,897 in `.reloc`. Nearly all are addresses of code that sits elsewhere
  than in retail ([What is left](#what-is-left)).

## What changed from 1.0

Retail's 1.01 DLLs, compared with 1.0's function by function: 21 server
functions and 4 client functions differ.

- **The player:** `CBasePlayer` grows to 0x840 bytes with two saved
  integers, `t2` and `t3` (the names are in retail's save table). They
  keep the upgrade menu's two tier numbers, which 1.0 worked out in
  locals; `Spawn` clears them and the `BuyKey` message sends them. The
  flashlit entity's skin moves from `iuser4` to `iuser3`.
- **Steps:** no footstep sound, and for the volume none at all, while
  `iuser4` is 1, 5 or 6 (`pm_shared.c`, in both DLLs).
- **Monsters:** barneys, scientists and grunts see with
  `VIEW_FIELD_NARROW`; the barney's M16 fires a bullet again, and his
  shotgun takes the muzzle from the model's third attachment instead of a
  vector nothing set. 1.0's two `// sic` lines there are gone with it.
- **Saved touch functions:** the server exports two more functions,
  `CRotDoor::DoorTouch` (the rotating door that a headcrab can't open)
  and `Czomspit::Touch`, whose code is 1.0's. The game saves touch
  functions by their exported names, so in 1.0 a saved game lost these
  two. The export also gives the door function's name, which the 1.0
  source had to guess (`RotDoorTouch`).
- **Debug output:** "Saving entity" and "Invalid function pointer in" are
  back in `CBaseEntity::Save` and `CSave::WriteFunction`.
- **The buy panel:** `BuyKey` lights the bought second-tier buttons and
  dims all the others, so a panel opened after a respawn no longer shows
  the previous class's choices; it dims the whole third-tier row before
  lighting the bought ones. A third-tier number of 0 now prints "wrong
  upgrade number t3", as retail does. The Rusher menu hides the class
  buttons through the same helper as the Crasher menu.

`1f205e2`'s and `1738f2f`'s commit messages list each change.

## The retail files

The retail DLLs are not in this repository. They come from either archive
on ModDB; both hold the same two DLLs:

| | 1.01 hotfix | 1.1 |
|---|---|---|
| Page | <https://www.moddb.com/mods/half-life-zombie-edition/downloads/zombie-edition-hotfix-to-101> | <https://www.moddb.com/mods/half-life-zombie-edition/downloads/zombie-edition-v-11> |
| File | `ZombieEdition1_01.rar`, 5,422,917 bytes | `ZombieEd11.rar`, 50,387,707 bytes |
| SHA-256 | `8cf043f6aa04fd3be38e356740f1cd91f8733eafa6f967b750b5f5986cdf90db` | `d70f81863cbab3ba1c91743d12edc2d9b204d5c80c1d2d553ea60a14e6560c2a` |
| MD5 (as ModDB lists it) | `7c69fa94d03226a25b603f5d1d2cb066` | `ec9efb0f2ed58b5fa48f0ccfba5a52fb` |
| Contents | 18 files: the two DLLs, `liblist.gam`, four maps, five HUD sprites, five grunt models and a sound | 288 files: the whole mod |

ModDB answers scripted downloads with a browser check, so fetch them with a
browser. Both are RAR files; `bsdtar -xf` unpacks them into the mod folder
`zombie/`. The hotfix goes into an installed 1.0. Its
`zombie/liblist.gam` says `version "1.01"`, and so does 1.1's. Both
archives date the DLLs 22 November 2008; RAR keeps local times, so the
hours depend on the packer's time zone.

## Rebuilding

What you need is the open beta's list ([What you
need](zombie-edition.md#what-you-need)), with a checkout of `hlze_1.0.1`.
From a checkout of `main`:

```sh
git worktree add ../zombie-1.01 hlze_1.0.1    # or: git clone -b hlze_1.0.1 <repo> zombie-1.01
RETAIL=/path/to/zombie VC_TOOLCHAINS=/path/to/toolchains \
    tools/release/zombie-edition.sh 1.01 ../zombie-1.01 ../zombie-1.01-build
```

The first argument picks the release (`beta`, `1.0` or `1.01`); the rest
is as for the open beta. The script does 1.0's steps with 1.01's values:

- **Server:** the tree at `E:\SIERRA\SDKNew`, a full build of 103 sources,
  the link that creates `hl.pdb` at 2008-03-29 12:09:03 UTC, and 1,158
  more links at 2008-11-22 14:59:50 UTC for the PDB's age, 1,159. Retail
  1.01's PDB is 1.0's file (same path and signature) with 32 more links,
  made within a day. The server's LINK runs on Wine's builtin
  `msvcrt.dll`, as for 1.0 ([why](zombie-edition-1.0.md#rebuilding)).
- **Client:** a full build of 60 sources, LINK at 2008-11-22 11:43:50
  UTC, on the CD's runtime. Four sources compile with `/YX`, which
  `cl_dll.dsp` gives them; the rest without, as for 1.0
  ([below](#what-in-the-source-is-not-known-from-retail)).

Both DLLs take about 16 minutes on our machine, most of it the server's
links. Expected output: the server `identical to retail`, SHA-256
`0b1cbc9788f513626b3e45c5e9ca1d1bf5148f77d90665b85b868919deb506d7`; the
client `differs from retail`, SHA-256
`818874f88f7879d970baf0dbb4c660ecd7c5e2cbadd4e2fe129174edb2dc2194`, and
`157218 of 421888 bytes differ`. Exit code 1, because the client is not
identical.

[Building without the stand-ins](zombie-edition.md#building-without-the-stand-ins)
works the same way: `HLZE_NO_SIC` leaves out the open beta's, 1.0's and
1.01's stand-ins. The server then matches 3,437 of its 3,445 game
functions, and the code around them moves. The client's four `/YX`
sources and the left-out `Game_GetOrientation` stay, as in the open beta.

## What in the source is not known from retail

[1.0's page](zombie-edition-1.0.md#what-in-the-source-is-not-known-from-retail)
lists what 1.0's source chose; it all still applies, except for what 1.01
replaces here:

- **The `.pch` states.** 1.0 gives nine server files a `.pch` of their
  own in `hl.dsp`, as stand-ins for build history. In 1.01 four keep one
  (`barney`, `client`, `effects` and `hlze_babycrab`); the other five
  compile against the shared `.pch` again, which is where retail 1.01's
  objects have their header inline functions (`b866876`). Retail 1.01's
  PDB has 32 more links than 1.0's, so its last builds recompiled at
  least those five; which builds they were is not known.
- **The server's stand-ins.** 1.0's stand-in in `plats.cpp` is gone:
  retail 1.01 emits `CFuncTrackTrain::ObjectCaps` after
  `CFuncTrackTrain::Next`, where the file without it puts it. A new one
  in `buttons.cpp`, an unused inline function right before
  `CMomentaryRotButton::UpdateSelfReturn` (15 to 400 lines work), moves
  `CBaseButton::ObjectCaps` before that function, as in retail. Both are
  under `#ifndef HLZE_NO_SIC`.
- **`CWeaponCycler::UseDecrement`** is defined in the class above
  `iItemSlot`, not at the end of `h_cycler.cpp` as in 1.0: retail 1.01
  emits it there (`1738f2f`). Its code is the same.
- **The client's inliner stand-in.** `5898170` gives `__MsgFunc_T1Chckd`
  one free inline site instead of 1.0's two: with the Rusher menu going
  through `HideClassButtons`, that is what makes VC6 inline the first two
  button groups of each menu, as retail does.
- **The client's `.pch` states.** 1.0's client is a full build without
  `/YX`. In 1.01, `cl_dll.dsp` gives four files `/YX` in the Release
  configuration: `hl_baseentity.cpp`, `hl_weapons.cpp`, `hl_wpn_glock.cpp`
  and `ammo.cpp` (`edf98e8`). Retail 1.01's objects for these four have
  their header inline functions where VC6 emits them in a build with a
  `.pch`, and every other object has them where 1.0's build does. The
  first three are the client files that include `player.h`, which 1.01
  changed; why `ammo.cpp` was built that way, and which builds they were,
  is not known. `/YX` for the whole project puts the VGUI
  objects out of order (14 of `vgui_TeamFortressViewport.obj`'s
  functions).
- **The client's layout stand-ins.** With those states, two of the open
  beta's stand-ins return (`edf98e8`): `HLZE_AmmoStandIn`, 37 empty
  statements in `ammo.cpp` (35 to 38 give retail's order; compiling
  `ammo.cpp` twice, against the `.pch` its first compile made, puts 8 of
  its functions out of place instead), and SDK 2.1's
  `Game_GetOrientation`, which 1.0 had back, left out of `hl_weapons.cpp`
  again, so that `CBaseEntity::BodyTarget` and `Illumination` come after
  `HUD_PostRunCmd`. Leaving out `Game_GetSequence` instead gives that
  order too, but then LINK keeps fewer of retail's copies of identical
  functions (about 57,000 more bytes differ). `HLZE_UtilStandIn` has the
  open beta's two more copy lines again, 35 absolute fixups: LINK counts
  dead functions in `.reloc`'s virtual size, and without
  `Game_GetOrientation`'s two fixups these keep it at retail's 0x8fa4.
- **`CZEPanel`'s constructor** is defined in its class in
  `hlze_vgui_zepanel.h`, not out of line in `vgui_TeamFortressViewport.cpp`
  (`c9841d6`). Retail emits `CViewPortInputHandler::mousePressed` after
  the panel's functions, and VC6 does so only when the constructor is a
  header inline function. Its code is the same. Retail 1.0's object has
  the same order ([What is left](#what-is-left)).
- **`CZEButton::Highlight` is written long-hand** (`r = r + 60`), like
  `Dim`. It compiles to the same code as `r += 60`, but it makes the
  function bigger to VC6's inliner, and only then does `BuyKey` inline the
  calls retail inlines: the first 37 `Dim` and `Highlight` calls, then
  `ShowCrasherMenu` and `ShowRusherMenu` at the end, but none of their own
  calls ([vc6-notes](vc6-notes.md#the-inliners-budget)). Other spellings
  that change the size by as much would do the same.
- **The dimmed third-tier row.** 1.0 dimmed it in `case 0` of the
  third-tier switch. Retail 1.01 dims the nine buttons before the switch
  and has no `case 0`, so the source does too.

### `// sic` lines that keep retail's behaviour

1.0's list without the barney's two ([above](#what-changed-from-10)): the
open beta's typo `"Swtich to OpenGL mode"` (twice in `hud_redraw.cpp`),
`m_hSpriteFilled` in `cl_dll/health.h`, which `Draw` fills the headcrab's
gauge with and nothing loads, and a `Classify()` and a `GetBodygroup()`
whose results are not used (`dlls/player.cpp`, `dlls/zombie.cpp`).

## How far it got

1.01's code was ported from 1.0's reconstruction function by function,
against retail 1.01, then placed (2026-12-02 and 03). Bytes from release
builds:

| Commit | Server: game functions matching | Client functions | Server: bytes differing | Client: bytes differing |
|---|---|---|---|---|
| `9fe6b74` (1.0, where this branch starts, against 1.01) | 3,424 of 3,445 | all but 4 (`PM_PlayStepSound`, `PM_UpdateStepSound`, `__MsgFunc_BuyKey`, `ShowRusherMenu`) | | |
| `1f205e2` | 3,445 of 3,445 | all but `__MsgFunc_T1Chckd` | 87,001 of 1,093,687 | 283,873 of 421,888 |
| `5898170` | 3,445 of 3,445 | all | 87,001 | 261,567 |
| `1738f2f` | 3,445 of 3,445, export table complete | all | 70,239 | 261,567 |
| `b866876` | 3,445 of 3,445 | all | **0** | 261,567 |
| `c9841d6` | 3,445 of 3,445 | all | **0** | 260,346 |
| `edf98e8` | 3,445 of 3,445 | all | **0** | 157,218 |

After `5898170` every server function matched, yet 87,001 bytes differed.
The two missing exports made `.rdata` 0x68 bytes short, and 87 functions in
seven objects sat at other places inside their objects: small header inline
functions emitted before or after a neighbour.

The client had the same kind of misplaced functions: at `b866876`, 59 in six
objects, 30 of them in `ammo.obj` and 24 in `hl_weapons.obj`, the rest in
`hl_baseentity.obj`, `hl_wpn_glock.obj`, `vgui_TeamFortressViewport.obj`
and the C runtime's `frame.obj`. `c9841d6` places the viewport's and
`edf98e8` the others. 528 client functions then sit at retail's address,
against 94 before.

The last client function, `__MsgFunc_BuyKey` (11,344 bytes), took the
longest: retail inlines 37 of its 182 `Dim` and `Highlight` calls and two
of its four menus, and only one set of spellings among those tried gives
that ([above](#what-in-the-source-is-not-known-from-retail)).

## What is left

**The client's kept copies.** As in 1.0: every client function compiles
to retail's code, and every object has its functions in retail's order,
but LINK keeps other copies of identical functions than retail's, and the
code around them moves. As for the open beta, the copies follow from
LINK's sort of all identical functions, dead ones included, so they depend
on dead code the image doesn't show. Searches for one dead function, like
`HLZE_UtilStandIn`'s, found none that gives retail's copies in both 1.01
and 1.0.

**1.0's client.** Retail 1.0's viewport object has the same constructor
order. 1.0's tree with the constructor in its class and without
`Game_GetOrientation` also has every object in retail 1.0's order, but its
release build moved further from retail (237,886 bytes differ instead of
207,848) because LINK keeps other copies. `hlze_1.0.0` took the
constructor change on 2026-12-06 (`ecbd952`) with the rest that made 1.0's
client identical ([1.0's page](zombie-edition-1.0.md#how-far-it-got)):
the buy panel's code in the viewport's file, five source corrections and
stand-ins fitted under Wine's sort. This branch doesn't have them yet; its
code has the same five places.

## Check it yourself

1. Check an archive and the retail files against [The retail
   files](#the-retail-files):

   ```sh
   sha256sum ZombieEdition1_01.rar
   bsdtar -xf ZombieEdition1_01.rar
   sha256sum zombie/dlls/hl.dll zombie/cl_dlls/client.dll
   ```

2. Build and compare:

   ```sh
   RETAIL=$PWD/zombie VC_TOOLCHAINS=/path/to/toolchains \
       tools/release/zombie-edition.sh 1.01 ../zombie-1.01 ../zombie-1.01-build
   echo $?
   ```

   Expected: as in [Rebuilding](#rebuilding). The server part prints a
   full build of 103 sources, link 1 of 1159 at 2008-03-29 12:09:03 UTC and
   links 2 to 1159 at 2008-11-22 14:59:50 UTC.

3. Count the client's differing bytes per section:

   ```sh
   cmp -l path/to/built/client.dll zombie/cl_dlls/client.dll | awk '
       { o = $1 - 1
         if (o < 4096) s = "headers"; else if (o < 274432) s = ".text"
         else if (o < 364544) s = ".rdata"; else if (o < 385024) s = ".data"
         else s = ".reloc"
         n[s]++ }
       END { for (s in n) print s, n[s] }'
   ```

   Expected, in some order: headers 2, `.text` 135869, `.rdata` 1600,
   `.data` 850, `.reloc` 18897. `cmp` counts from 1, hence
   `$1 - 1`; the bounds are the sections' file offsets.

4. The parts besides code:

   ```sh
   TZ=UTC objdump -p hl.dll | grep -E 'Time/Date|format NB10'
   TZ=UTC objdump -p client.dll | grep -E 'Time/Date|format NB10'
   ```

   Expected for `hl.dll`, on retail's file and on yours:

   ```
   Time/Date		Sat Nov 22 14:59:50 2008
   Time/Date stamp 		49281e66
   (format NB10 signature 5f31ee47 age 1159 pdb E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb)
   ```

   and for `client.dll` (no PDB line):

   ```
   Time/Date		Sat Nov 22 11:43:50 2008
   Time/Date stamp 		4927f076
   ```
