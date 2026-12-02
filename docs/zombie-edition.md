# Half-Life: Zombie Edition (open beta)

Half-Life: Zombie Edition is a single-player mod for Half-Life by the
Fornever team. The player starts as a headcrab, takes over a host's body
and plays on as a zombie of one of three classes, Crasher, Rusher or
Breeder: claws and spit instead of guns, experience from feeding on bodies,
and mutations bought with it. The open beta came out on ModDB on
31 October 2008, as a Halloween special. It ships two game DLLs, both built
with Visual C++ 6.0 (VC6):

- `dlls/hl.dll`, the server: the game logic, monsters and weapons;
- `cl_dlls/client.dll`, the client: the HUD, the class and mutation menus
  and the screen effects.

The first full release, 1.0, has [its own page](zombie-edition-1.0.md),
and so do the 1.01 hotfix's DLLs, which 1.1 ships unchanged
([1.01 and 1.1](zombie-edition-1.01.md)).

The branch [`hlze_beta`](../../../tree/hlze_beta) holds the reconstructed
source of both. It is Valve's Half-Life SDK history up to the tag `v2.1`
(`e84d041`, 2000-11-07), plus 19 commits without merges: seven that take in
Valve code of later SDK releases which the mod has, then twelve of the mod's
own. Each commit message says what the change matched and why. This page
describes commit `36b4a9b`, the head of the branch.

## Status

Neither DLL rebuilds byte for byte yet. Every client function and all but
one server function compile to retail's code, and the build reproduces
what the images record about how they were built: the time stamps, the
debug record and the Rich headers. What differs is where code sits, so
addresses move.

| | Server | Client |
|---|---|---|
| File in the mod folder | `dlls/hl.dll` | `cl_dlls/client.dll` |
| Size | 1,114,167 bytes | 413,696 bytes |
| Linked (PE time stamp, UTC) | 2008-10-31 16:50:22 | 2008-10-30 11:06:39 |
| Project | `dlls/hl.dsp`, "hl - Win32 Profile" | `cl_dll/cl_dll.dsp`, "cl_dll - Win32 Release" |
| Retail SHA-256 | `cc5392d7f5b575965e1e53b69545d60361078a677bc634ec577eca5b9aab9011` | `03f074b91af4bcb7b03f446949eeac801b0580622df2eb4501a546916971d4cc` |
| Rebuilt SHA-256 | `3d9480520b6172f2906ae6104c30b6c9d6b8aecda32aab0de69db843dcb1885e` | `455a9e8342a08b9fb5ef5c045edc2108e883b3bee1d74795ade6a372469a32c6` |
| Result | 788,273 bytes differ | 121,641 bytes differ |
| First identical at | not yet | not yet |

Verified on 2026-12-02 with a release build of `36b4a9b`, by SHA-256 and
`cmp`.

Equal to retail in both files: the size, every time stamp, the Rich header,
the position of the PE header, the section sizes in the file and the export
table, and in the server the debug record and the size of the relocation
directory. The differing bytes:

- **Server, 788,273:** 2 in the headers (the entry point and the virtual
  size of `.text`), 716,979 in `.text`, 15,037 in `.rdata`, 19,985 in
  `.data`, 8 in `.idata` and 36,262 in `.reloc`.
- **Client, 121,641:** 2 in the headers (the entry point and the size of
  the relocation directory), 103,805 in `.text`, 3,563 in `.rdata`, 104 in
  `.data` and 14,167 in `.reloc`.

Nearly all of them are addresses. A function that sits a few bytes away
from retail's place changes every call and pointer to it, and so do the
functions behind it. [What is left](#what-is-left) lists the causes.

## What the code is

**The tree.** The server's debug record names
`E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb`: the output folder of the Profile
configuration of the `hl` project, in a tree called `SDKNew`. The server
has every entity of SDK 2.2b's single-player game code except
`monster_player`, `my_monster` and `trip_beam`, and 22 of the mod's own.

**The base, by comparing retail with builds of every SDK release:**

- The shared code and the client are SDK 2.1's. Neither DLL has voice code
  (no `sv_alltalk`, no `HUD_VoiceStatus`), which 2.2 added, and the client
  exports `HUD_GetStudioModelInterface`, new in 2.1 (`3e2ab0c`).
- The single-player game code is SDK 2.2b's, the first public release that
  has it (`3e2ab0c`: the same 50 files as They Hunger's `9955f36`). So are
  the game cvars (`9bab1b3`), the game rules, grenade toss and item pickups
  (`1fef728`), and the weapons (`e57d466`): the crowbar plays
  `events/crowbar.sc`, the player counts its ammo with `TabulateAmmo`,
  player bullets go through `FireBulletsPlayer` and its shared random seed,
  and `CBaseEntity` ends in 2.2b's thirteen ammo and weapon-state members.
- The player is SDK 2.3's (`ed4a416`): 2.3's status bar
  (`"1 %p1\n2 Health: %i2%%\n3 Armor: %i3%%"`), `ImpulseCommands` with
  `decalfrequency`, and 2.3's members up to `m_flNextChatTime`, where the
  mod's own begin. It lacks 2.3's HLTV director message and `FL_PROXY`
  mask, as 2.1's shared headers do. Four weapon details are 2.3's too
  (`896fcd2`).
- The client rolls the view when strafing with Deathmatch Classic's
  `V_CalcViewRoll` and its two cvars, `cl_rollangle` and `cl_rollspeed`,
  from the `dmc` client of SDK 2.2 and 2.3. Retail scales the roll by 6
  instead of 4 (`eb2f0c3`).
- The server is built from SDK 2.2b's `hl.dsp` in its Profile
  configuration, whose flags are Valve's own: `/G5 /MT /W3 /Zi /O2 /YX /FD`
  without `CLIENT_WEAPONS`, linked with `/profile /debug`. The client is
  SDK 2.1's `cl_dll.dsp` in its Release configuration.

Which tree the team started from is not known; these are the releases
whose text matches retail.

**Files of its own.** LINK's Rich header counts every object. The server
has 105 C++ objects: three from the C runtime, SDK 2.2b's `hl.dsp` list
without `voice_gamemgr.cpp` (97), and five more. The client has 68: eleven
from the runtime, SDK 2.1's `cl_dll.dsp` list (53), and four more. So the
mod added five source files to the server and four to the client. Their
names are not known; the branch calls them `hlze_*`:

| File | What it holds |
|---|---|
| `dlls/hlze_babycrab.cpp` | `weapon_babycrab`, which throws baby headcrabs (made from `squeakgrenade.cpp`) |
| `dlls/hlze_barnaclegun.cpp` | `weapon_barnaclegun`, a torn-off barnacle that spits, and its `barnaclespit` |
| `dlls/hlze_claws.cpp` | `weapon_claws`, the zombie's claws and spit (made from `crowbar.cpp`), with `zomspit` and the `feromone` cloud |
| `dlls/hlze_fastzombie.cpp` | `monster_fast_zombie`, a leaping zombie that fades from sight on hard skill |
| `dlls/hlze_hclaws.cpp` | `weapon_hclaws`, the headcrab's leap and bite (made from `crowbar.cpp`) |
| `cl_dll/hlze_hud_exp.cpp` | the experience counter |
| `cl_dll/hlze_galluc.cpp` | the hallucination screen effect |
| `cl_dll/hlze_vgui_zepanel.cpp` | the buy panel for mutations |
| `cl_dll/hlze_hud_zemenu.cpp` | the menu that the `menuopen` message opens |

Retail's link order puts the server's five among Valve's files where names
without our prefix sort: the baby-crab gun after `apache`, the barnacle gun
after `barnacle`, the claws after `cbase`, the fast zombie after `explode`,
the headcrab's claws after `hassassin`. `hl.dsp` lists them there. The
client's four follow `ev_hldm.cpp`, `tri.cpp`,
`vgui_TeamFortressViewport.cpp` and `view.cpp` in SDK 2.1's list, where
retail's link order has them.

The rest of the mod sits in Valve's files, marked with `Zombie Edition`
comments (49 of Valve's files have them):

| Files | The mod's code in them |
|---|---|
| `player.cpp`, `player.h`, `client.cpp` | the zombie classes, experience and mutations; taking over a host, jumping off it and restarting as a bare headcrab; bringing marked dead monsters back; run speed per class |
| `headcrab.cpp` | what a headcrab's leap turns its victim into; a headcrab picked up as ammo |
| `barney.cpp`, `hgrunt.cpp`, `scientist.cpp` | `monster_zombie_barney`, `monster_zombie_grunt1` and `2`, `monster_zombie_scientist`; humans that drop, find and pick up weapons; armed scientists; a player with claws feeding on the bodies |
| `zombie.cpp`, `defaultai.cpp` | `monster_zombie_dead`; zombies that get back up after a fall and drop armed grenades; the `Zombify` schedule |
| `turret.cpp` | `monster_infested_turret`, `monster_infested_miniturret`, `monster_infested_sentry`: turrets taken over by headcrabs |
| `items.cpp`, the client's `flashlight.cpp` | `item_crabsuit`; the crab suit's flashlight covers the screen in blood |
| `mp5.cpp`, `shotgun.cpp`, `wpn_shared/hl_wpn_glock.cpp` | `misc_mp5_empty`, `misc_shotgun_empty`, `misc_glock_empty` and `misc_9mmhandgun_empty`, the guns that zombified humans drop |
| `effects.cpp`, `barnacle.cpp`, `squeakgrenade.cpp`, `triggers.cpp`, `world.cpp` | `env_warpball`; a dead barnacle drops the barnacle gun; the squeak nest throws headcrabs; triggers for headcrabs or zombies only; the light level under which a stealthy player goes unseen |

Unlike They Hunger's, the base classes changed. Retail's save tables name
new members of `CBaseEntity` (`IsHeadCrabNow`, `DeadZombieBodyNum`),
`CBaseMonster` (`m_flZombify`) and `CBasePlayer` (`zombieclass`,
`SpawnedAsHeadcrab` and more), and its code addresses others the tables
leave out. The branch gives the classes retail's layout; members known only
by their offset are named after it and marked `// TODO`.

## The retail files

The retail DLLs are not in this repository. They come from the open beta's
archive on ModDB:

- Page: <https://www.moddb.com/mods/half-life-zombie-edition/downloads/zombie-edition-open-beta-version>.
- File: `ZombieEditionBeta.rar`, 25,016,569 bytes, SHA-256
  `4416dde08653cb94f9249fc8a7232f2d33fa3947db53f2bbfed5fa42763cc081`
  (ModDB lists its MD5, `a3a9554a8ca799877eb6de3a17377833`).

ModDB answers scripted downloads with a browser check, so fetch it with a
browser. The archive is a RAR file. bsdtar (libarchive) unpacks it
(`bsdtar -xf ZombieEditionBeta.rar`): 173 files in 16 folders, all in the
mod folder `zombie/`. Debian's 7-Zip lists the archive but can't unpack it
("Unsupported Method"). The two DLLs are:

| Entry | Size | Date in the archive | SHA-256 |
|---|---|---|---|
| `zombie/dlls/hl.dll` | 1,114,167 | 2008-10-31 22:50:23 | `cc5392d7f5b575965e1e53b69545d60361078a677bc634ec577eca5b9aab9011` |
| `zombie/cl_dlls/client.dll` | 413,696 | 2008-10-30 17:06:40 | `03f074b91af4bcb7b03f446949eeac801b0580622df2eb4501a546916971d4cc` |

The dates in the archive are six hours later than the link times in UTC.
`zombie/liblist.gam` says `game "Half-Life: Zombie Edition"`,
`version "BETA"`, `hlversion "1110"`, `type "singleplayer_only"`,
`startmap "betamap.bsp"` and `gamedll "dlls/hl.dll"`. It also names a Linux
server, `dlls/hl_i386.so`, which the archive doesn't have. The unpacked
`zombie/` folder is what the release script's `RETAIL` variable expects
(see below).

## Rebuilding

### What you need

- The toolchain folder from [setup.md](setup.md). This mod uses `vc6/`
  (Visual C++ 6.0 Professional, no service pack) and `wineprefix/`.
  [compilers.md](compilers.md) says where the compiler comes from.
- Wine (we used Debian's 10.0 with a win64 prefix), libfaketime (we used
  Debian's 0.9.10, with `FAKETIME_DISABLE_SHM=1` set: without it LINK
  stopped at the server's first link), Python 3 (standard library only),
  `sha256sum` and `cmp`.
- A checkout of the `hlze_beta` branch.

The branch stores its sources with CRLF line ends and has no
`.gitattributes`. Leave `core.autocrlf` off (the default on Linux), so git
checks the files out as stored. We haven't tested whether LF line ends
change the build.

### Commands

From a checkout of `main`:

```sh
git worktree add ../zombie hlze_beta    # or: git clone -b hlze_beta <repo> zombie
VC_TOOLCHAINS=/path/to/toolchains tools/release/zombie-edition.sh beta ../zombie ../zombie-build
```

- The third argument picks `server`, `client` or `both` (the default).
- `../zombie-build` is the build folder. The script creates it if needed.
  It holds the build's copy of the Wine prefix, with the source tree laid
  out at retail's path inside it.
- To compare with your own retail copy as well, set `RETAIL` to the
  unpacked mod folder:

  ```sh
  RETAIL=/path/to/zombie VC_TOOLCHAINS=/path/to/toolchains \
      tools/release/zombie-edition.sh beta ../zombie ../zombie-build
  ```

For each DLL the script prints the path of the built file, its SHA-256,
retail's SHA-256 and `identical to retail` or `differs from retail`. With
`RETAIL` set it also runs `cmp` against `dlls/hl.dll` or
`cl_dlls/client.dll` there. It exits with 0 only if every DLL it built is
identical, so for Zombie Edition it exits with 1. The server takes longest,
about a quarter of an hour on our machine: it compiles 105 files and links
1,038 times. `HLZE_PDB_LINKS=2` cuts the links to two for a quick check;
the debug record's age then differs from retail's.

### Building without the stand-ins

The [placeholders](#placeholders) and the [source that steers the
compiler](#source-that-steers-the-compiler) sit under `#ifndef HLZE_NO_SIC`.
A normal build includes them. To compile the plain code instead, define the
macro in both projects: add `/D "HLZE_NO_SIC"` to the configuration's
`# ADD CPP /nologo` line in `dlls/hl.dsp` and `cl_dll/cl_dll.dsp`, or pass
`--cpp-add=/DHLZE_NO_SIC` to `tools/build_dsp.py`.

Such a build is for playing and changing the code, not for matching: both
DLLs move further from retail, and the server's `.text` grows by 256 bytes
and the client's by 16. The [`// sic` line that keeps retail's
behaviour](#-sic-lines-that-keep-retails-behaviour) stays, and so do the
other things that steer the build: file and definition order, the seven
`/Fp` options, spellings chosen for matching that are ordinary code, and
the left-out `Game_GetOrientation`.

### What the script does for the server

Retail's debug record names its PDB (program database, the file LINK
writes debug information to): `E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb`.
`dlls\Profilehl` is the output folder of `hl.dsp`'s Profile configuration,
so the tree was at `E:\SIERRA\SDKNew`. The script rebuilds that setting and
the PDB's history:

1. **The tree.** It copies the toolchain's Wine prefix into the build
   folder, maps a folder of the build folder as drive `E:` of the copy, and
   lays out the checkout there at `SIERRA\SDKNew`, as symlinks, so the
   build writes nothing into the checkout.
2. **A full build.** It deletes `dlls\Profilehl` and builds
   `hl - Win32 Profile` of `dlls\hl.dsp` into it: all 105 sources (102 C++,
   3 C) in project order. CL creates and reuses one `vc60.pch` (the
   precompiled header of `/YX`), as in the IDE, except for the seven files
   that the branch's `hl.dsp` gives a `.pch` of their own (see
   [Build stand-ins](#build-stand-ins)). The DLL is linked as `hl.dll`,
   the name retail has.
3. **The PDB's history.** Retail's debug record names a PDB created on
   2008-03-29 12:09:03 UTC (its signature) and written by 1,038 links (its
   age). The full build's link runs with the clock at that creation time
   and writes a fresh `hl.pdb`. Then the script links the same objects
   1,037 more times with the clock at retail's link time,
   2008-10-31 16:50:22 UTC.

The clock is libfaketime's, with `TZ=UTC`, and only LINK runs under it.
`tools/release/zombie-edition_server.py` does steps 2 and 3. No incremental
build is replayed.

### What the script does for the client

The client was linked without `/debug`. It has no debug directory, so no
path reaches the image and the source location doesn't matter. The script
builds `cl_dll - Win32 Release` of `cl_dll/cl_dll.dsp` into an empty folder:
60 sources (57 C++, 3 C) in project order with one `vc60.pch`, LINK's clock
at 2008-10-30 11:06:39 UTC.

The flags, from the two `.dsp` files:

| | Server (`hl.dsp`) | Client (`cl_dll.dsp`) |
|---|---|---|
| Compile | `/G5 /MT /W3 /Zi /O2 /YX`, defines `NDEBUG WIN32 _WINDOWS QUIVER VOXEL QUAKE2 VALVE_DLL`; seven files add `/Fp` | `/MT /W3 /GX /Zi /O2 /YX`, defines `WIN32 NDEBUG _WINDOWS` |
| Link | `/subsystem:windows /dll /profile /debug /machine:I386 /def:.\hl.def` | `/subsystem:windows /dll /map /machine:I386`, plus the SDK's `utils/vgui/lib/win32_vc6/vgui.lib` |
| Sources | 102 `.cpp`, 3 `.c` | 57 `.cpp`, 3 `.c` |

The script leaves out the IDE-only `/FD`.

### Toolchain files

These builds used the files below. [setup.md](setup.md) explains how to
assemble them.

| File | Version | SHA-256 |
|---|---|---|
| `vc6/VC98/BIN/CL.EXE` | 12.00.8168 | `d9220fdfaf355c81f26e7b03c5dc628ec72ff81c99dc38ed98b1ad4bdbbb309c` |
| `vc6/VC98/BIN/C1.DLL` | 12.00.8168 | `ee14a2603a1339f95db2e396751f7e51b50e421731229fb2416a01f974689d80` |
| `vc6/VC98/BIN/C1XX.DLL` | 12.00.8168 | `4095e9e8de5ac4b13dbfe310abb8de711475b1a92c5f94375919947937f3237e` |
| `vc6/VC98/BIN/C2.DLL` | 12.00.8168 | `45187b0b6288240f73272a7c61e6329c50048a76e57db3bb87b6f0229e09e27d` |
| `vc6/VC98/BIN/LINK.EXE` (as on the CD) | 6.00.8168 | `08d3a4c9701c8f6c871b2c48bd74d07422aa1f86e5d9a4ddb2c9bd6a88b857e7` |
| `vc6/nativecrt/LINK.EXE` (MSVCRT import renamed) | 6.00.8168 | `a48e47ff5c7410276e1fc78c5e7d7107d5202386439b0b60543147d719997336` |
| `vc6/nativecrt/MSVCRX.DLL` (the CD's `MSVCRT.DLL`) | 6.00.8168 | `fb6260b07c05bdbcb6928156da514be5b6b69f095b335692ba46c561d85bd5f8` |
| `vc6/VC98/LIB/LIBCMT.LIB` | | `1ef9c27b4f76031e40fcbdf7d518adc4969f90d6a00dd1ea88697907268c1b2b` |
| `vc6/VC98/LIB/OLDNAMES.LIB` | | `348a220e94f90bd9f530514ae59ff9b044b76e2056f52b45df406c12d2156afb` |
| `vc6/VC98/LIB/KERNEL32.LIB` | | `cd4a546f71481319aeee455aa0fb51698a094f9d3e6d8339acf445489a263c68` |
| `vc6/VC98/LIB/USER32.LIB` (client only) | | `0a3c34c4daec09c1b9fd163d5d0b2ee9a6cbe0b3e863ae81a1fae3b9f936fd19` |
| `vc6/VC98/LIB/WINMM.LIB` (client only) | | `bb098679a802afdbc6fdaac03dfe1ea81453a36f6d4768b1c1cd092b1dbe9342` |
| `vc6/VC98/LIB/WSOCK32.LIB` (client only) | | `3ac0ae32d0c9ea77813db7f4d2ea8eba23ae420b40a24845cbe36f6702fca4ba` |
| `utils/vgui/lib/win32_vc6/vgui.lib` (in the branch; client only) | | `df1d49f874c87ba1fbcfe0d164bec90d7940e81341c01c001a701b85ef46677a` |

The tools run on the CD's own `MSVCRT.DLL`, not on Wine's builtin one. LINK
uses the runtime's `qsort` to order the functions inside each import list
and to choose which copy of identical functions it keeps, and Wine's
`qsort` breaks ties differently. For Zombie Edition the import lists say
that retail's linker broke ties like Wine's builtin, not like the CD's
runtime. Windows XP SP3's `msvcrt.dll` breaks them like Wine's builtin too,
but LINK doesn't run on it under Wine; see [What is left](#what-is-left).

Not tried: other Wine versions, and LINK on Windows itself.

### If your build differs

Compared with the rebuilt SHA-256 in [Status](#status):

| Symptom | Cause |
|---|---|
| Only the time stamps differ (COFF header and export directory; in the server the debug directory too) | LINK didn't run at retail's time |
| Server: the debug record's age differs | `HLZE_PDB_LINKS` was set, so the 1,038 links weren't replayed |
| Server: the PDB path and the size of the debug record differ | the tree wasn't at `E:\SIERRA\SDKNew` |
| Server: header inline functions at other places in `client.obj`, `effects.obj`, `buttons.obj`, `handgrenade.obj` and the three weapon objects of the mod | the seven files were compiled with the shared `.pch` (their `/Fp` lost) |
| Server: KERNEL32's thunks in retail's order; client: other kept copies of identical functions, and other orders inside the import lists | LINK ran on Wine's builtin `msvcrt.dll` |

## What the image holds besides code

A DLL also records how it was built. [reproducing.md](reproducing.md)
explains each part in general. For Zombie Edition:

| Item | `hl.dll` | `client.dll` | How the build gets it |
|---|---|---|---|
| PDB record: a debug directory entry in CodeView "NB10" format that names the PDB file | 55 bytes after the last section, at file offset 0x110000: `E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb`, signature 0x47ee315f (2008-03-29 12:09:03 UTC), age 1038 | none (no `/debug`) | The tree at that path on drive `E:` of the prefix copy; 1,038 links into a fresh PDB, the first at its creation time. Equal to retail. |
| Time stamps | COFF header, export directory and debug directory: 0x490b374e | COFF header and export directory: 0x4909953f | LINK runs with the clock frozen at retail's link time. Equal to retail. |
| Rich header: a block LINK writes before the PE header that counts the objects each tool made | Utc12 C 8168 ×122, Utc12 C++ 8168 ×105, Masm 6.13 7299 ×30, AliasObj 7291 ×3, Lib 8034 ×3, Import0 ×74, Linker 6.00 8168 ×1 | Utc12 C ×128, C++ ×68, Masm ×31, AliasObj 7291 ×2, Lib 8034 ×9, Import0 ×638, Linker 8168 ×3 | The CD's compiler and libraries, Valve's file lists and the mod's own files. Server C++: 102 project files and 3 library objects. Client C++: 57 project files and 11 library objects. No placeholder object is needed. Equal to retail. |
| PE header position (`e_lfanew`) | 0xe8 | 0xe8 | Follows from the number of objects. Equal to retail. |
| Imports | KERNEL32, 74 functions | USER32 3, WINMM 3, `vgui.dll` 544, WSOCK32 1, KERNEL32 65, in that order | The `.dsp` library lists give the DLLs and their order, which are retail's. The order inside each list is not retail's yet ([What is left](#what-is-left)). |
| Exports | 528, as `hl.dll`: `GetEntityAPI`, `GetEntityAPI2`, `GiveFnptrsToDll`, 267 entity factories, 258 decorated Think/Touch/Use members | 456, as `client.dll`: 38 client interface functions, 6 weapon and ammo factories, 412 decorated names | `hl.def` (`LIBRARY hl`) and the `EXPORT` macro; the client's `dllexport` declarations. Equal to retail (`5f5c7f1` dropped two `EXPORT`s retail doesn't have). |
| Dead code and identical-code folding (ICF: LINK keeps one copy of functions with identical bytes and relocations) | none: `/debug` turns `/OPT:REF` and `/OPT:ICF` off, so every function compiled stays in the image (retail keeps the barnacle gun's uncalled copy of `FindHullIntersection`) | on, and the choice of kept copy depends on dead functions too | For the client: LINK's sort over every foldable function, one dead stand-in included ([Placeholders](#placeholders)). |
| Function order inside an object | header inlines placed by `/YX`; seven objects show a `.pch` of their own | header inlines placed by `/YX` in a full build; `ammo.obj`, `hl_weapons.obj` and `vgui_TeamFortressViewport.obj` come from files that create the `.pch`, so the amount of their own text decides | The full build, the seven files' own `.pch`, and the stand-ins below |
| `.reloc` virtual size | 0x18512 | 0x8e0a, which also counts the absolute fixups of functions LINK dropped | Follows from the code, dead code included. Equal to retail. |
| `.bss`: uninitialised globals, which take no file space but are addressed by the code | ordered by a hash of their names | the same | Names, and two zero initialisers in the server ([The `.bss` layout](#the-bss-layout)) |
| Link order | `hl.dsp` order: every file in name order, `aflock` to `zombie`, with the mod's five among them | SDK 2.1's `cl_dll.dsp` order, with the mod's four where retail has them | `build_dsp.py` links in project order. |
| C runtime | `/MT`, static LIBCMT; no `/GX`, so no C++ exception runtime | `/MT`, LIBCMT with `/GX`'s exception objects | The CD's `VC98/LIB` |
| Padding | zero | zero | Wine hands LINK zeroed memory. |

**Precompiled header and build history.** With `/YX` (VC6's automatic
precompiled header) CL saves the state after a file's leading headers in
`vc60.pch`. A later file with the same leading headers reuses it; another
file rebuilds it. Whether a header is inside the `.pch` a file found, and
whether the file created that `.pch` or reused it, decides where the
header's inline functions land in the file's object. When a file creates
the `.pch`, they are emitted lazily, between the file's own functions, as
far as the compiler's intermediate code for the file's own text has
advanced. So the order of functions in an object shows which `.pch` its
source found, and sometimes how much text the source held.
[vc6-notes.md](vc6-notes.md#where-header-inline-functions-land) has the
rule.

## What in the source is not known from retail

The image gives every function body that the compiler emitted. It gives
names only through exports, save tables and strings, and nothing at all for
text that compiled to no code. So the source text is one spelling that
gives retail's bytes, not necessarily the mod's own. This section lists:

- placeholders for text the binary only measures;
- source that exists to steer the compiler;
- what decides the `.bss` layout;
- other choices the evidence leaves open, and names we made up;
- the build history the script stands in for.

Commit messages give the full reasoning. IL below is the intermediate
language that VC6's front end writes for the back end; its size is what the
compiler's placement decisions follow.

### Placeholders

All but the last are inline functions that nothing calls. VC6 compiles
such a function to IL and emits nothing for it: no code, no data, no
relocation, no symbol. The IL still counts where the compiler decides the
order of an object's functions. The last is a real function that nothing
calls, so LINK drops it from the client. Every name and body here is ours.

| Where | What | Why | Evidence |
|---|---|---|---|
| [`dlls/cbase.h:712-747`](../../../blob/hlze_beta/dlls/cbase.h#L712-L747) | `HLZE_CBaseStandIn`, a one-line inline function of 110 empty blocks `{ }` before `CBaseButton`, and 30 prototypes, `HLZE_CBaseStandIn_Sym00` to `Sym29` (`8ebfadc`) | It stands in for header text retail had there. With it `client.obj`, `effects.obj` and `buttons.obj` get their header inlines in retail's order. The prototypes keep the number of symbols the files declare the same modulo 64, which VC6's register choice in `nodes.obj` depends on ([vc6-notes.md](vc6-notes.md)). | 100 to 120 blocks give retail's order. The client compiles `cbase.h` too and is the same file with and without it. |
| [`dlls/plats.cpp:1163-1208`](../../../blob/hlze_beta/dlls/plats.cpp#L1163-L1208) | `HLZE_PlatsStandIn`, an inline function of 40 statements before `CFuncTrackTrain::Next` (`8ebfadc`) | Retail emits `CFuncTrackTrain::ObjectCaps` after `UpdateSound`; without the stand-in it comes earlier. | 35 to 300 statements give retail's order. |
| [`cl_dll/ammo.cpp:42-87`](../../../blob/hlze_beta/cl_dll/ammo.cpp#L42-L87) | `HLZE_AmmoStandIn`, 37 empty statements after `g_weaponselect` (`848fd5e`) | `ammo.cpp` creates its `.pch`, so VC6 emits the VGUI headers' implicit members (`Image`, `BitmapTGA`, `DesktopIcon`, `Cursor`, `App`) and `Dar<char>`'s lazily. Retail's `ammo.obj` interleaves them one step earlier than our text does. | 35 to 38 statements give retail's order, 34 and 39 don't. Measured with LINK on the CD's runtime. |
| [`cl_dll/vgui_TeamFortressViewport.cpp:70-130`](../../../blob/hlze_beta/cl_dll/vgui_TeamFortressViewport.cpp#L70-L130) | `HLZE_ViewportStandIn`, 50 empty statements after the globals (`848fd5e`) | The file creates its `.pch`. Retail has `FeignButton::IsNotValid` before `TeamFortressViewport::paintBackground` and `CMenuPanel::SetNextMenu` before `MsgFunc_MOTD`, so its text had more IL before those functions than ours. | Without the comment above it, 25 to 70 statements give retail's order (20 and 80 don't); with the comment, 50 do. |
| [`cl_dll/util.cpp:135-179`](../../../blob/hlze_beta/cl_dll/util.cpp#L135-L179) | `HLZE_UtilStandIn`, a function of 304 bytes with 35 absolute fixups that nothing calls, at the end of `util.cpp` (`8ebfadc`) | Retail's client had dead code that LINK dropped. Two numbers show it: `.reloc`'s virtual size, which LINK sets before it drops dead functions, says that retail's dead code had 35 more absolute fixups than ours; and the copies LINK kept of identical functions say that a dead function of about 304 bytes with 15 to 60 relocations sat at the end of `util.obj`. | With it `.reloc`'s virtual size is retail's (0x8e0a), and LINK keeps the copy of retail's object in 51 of the 52 folded groups the image shows. Fitted by search with LINK on the CD's runtime, not recovered: what retail's dead code was is not known. |
| [`cl_dll/hl/hl_weapons.cpp:1185-1190`](../../../blob/hlze_beta/cl_dll/hl/hl_weapons.cpp#L1185-L1190) | SDK 2.1's `Game_GetOrientation`, which nothing calls, left out (`848fd5e`) | Retail has `CBaseEntity::BodyTarget` and `Illumination` after `HUD_PostRunCmd`, so its text had less IL before `HUD_PostRunCmd` than SDK 2.1's. | Without `Game_GetOrientation` the order is retail's; without `Game_GetSequence` instead, it is not. |

Zombie Edition needs no placeholder objects: Valve's file lists and the
mod's nine files give retail's object counts exactly.

### Source that steers the compiler

These lines are needed for retail's code, but their text is ours. Retail
had something with the same effect. Each makes one function compile to
retail's instructions, and none changes behaviour.

| Where | What | Effect |
|---|---|---|
| [`dlls/combat.cpp:1592`](../../../blob/hlze_beta/dlls/combat.cpp#L1592) | Two more locals stored to in `CBaseEntity::FireBulletsPlayer` (`848fd5e`) | The count of stored locals, modulo 8, decides which of the two spread random numbers VC6 calls first. |
| [`dlls/barney.cpp:605`](../../../blob/hlze_beta/dlls/barney.cpp#L605), [`dlls/hgrunt.cpp:990`](../../../blob/hlze_beta/dlls/hgrunt.cpp#L990), [`dlls/scientist.cpp:311`](../../../blob/hlze_beta/dlls/scientist.cpp#L311) | `( pev ? pev : pev )->origin` in the three `PickupWeapon` functions (`848fd5e`) | Through `?:` VC6 doesn't keep the address of `pev->origin` in a register and reads the components at `pev + 8`, as retail does. An assignment or a direct subtraction is further from retail. |
| [`dlls/scientist.cpp:440-483`](../../../blob/hlze_beta/dlls/scientist.cpp#L440-L483) | `CScientist::Shotgun`: `EjectBrass` through an inline wrapper, `vecDir.x = vecDir.x * 1`, and two subscripts whose values go unused (`848fd5e`) | One inline level down, the subtraction gets a share of the inliner's budget too small to inline it, so VC6 calls it out of line as retail does. The multiply gives retail's x87 form in the inlined `Normalize()`; the two subscripts give retail's calls of `vecShellVelocity`'s constructors. |
| [`dlls/func_break.cpp:535-539`](../../../blob/hlze_beta/dlls/func_break.cpp#L535-L539), [`dlls/hlze_babycrab.cpp:119-122`](../../../blob/hlze_beta/dlls/hlze_babycrab.cpp#L119-L122) | Ten and three unused initialised locals in `CBreakable::TakeDamage` and `CBabyCrabGun::PrimaryAttack` (`848fd5e`) | Their IL raises the inliner's budget to what retail's text gave, behind retail's choices of which `Vector` constructors to inline. |
| [`dlls/hlze_claws.cpp:690-692`](../../../blob/hlze_beta/dlls/hlze_claws.cpp#L690-L692), [`cl_dll/hlze_vgui_zepanel.cpp:649-652`](../../../blob/hlze_beta/cl_dll/hlze_vgui_zepanel.cpp#L649-L652) | Two and three subscripts whose values go unused, in `CClaws::Fire` and `__MsgFunc_T1Chckd` (`848fd5e`) | Free inline sites: retail's inliner shares need them. In the panel's message function, only the first button group of each menu is then inlined, as in retail. |
| [`dlls/headcrab.cpp:456-464`](../../../blob/hlze_beta/dlls/headcrab.cpp#L456-L464) | 17 unused initialised locals at the start of `CHeadCrab::LeapTouch` (`36b4a9b`) | Their IL raises the inliner's budget so that the `Vector` calls of the blood trace stay out of line, as in retail. Only 17 works (13 to 16 and 18 to 20 don't), the count 1.0's `LeapTouch` needs too. |

VC6's inliner works with a budget: twice the caller's size, at least 1000,
shared among the call sites in evaluation order.
[vc6-notes.md](vc6-notes.md) has that rule and the others these lines use.

### The `.bss` layout

VC6 lays out a file's uninitialised globals in the walk order of a
1024-bucket hash of their names
([reproducing.md](reproducing.md#bss-order)), and puts zero-initialised
ones after them in declaration order. Renaming a global can move it.

- **Server:** `g_iHeadShot` in
  [`dlls/player.cpp:952`](../../../blob/hlze_beta/dlls/player.cpp#L952) and
  `g_iDarkLevel` in
  [`dlls/world.cpp:672`](../../../blob/hlze_beta/dlls/world.cpp#L672) are
  initialised to zero (`9a3d91f`). Retail has the headshot flag right after
  `gmsgGalluc`, which only the zero-initialised run allows; `world.obj` has
  no other zero-initialised data, so the dark level stays at retail's place
  after `g_flWeaponCheat`. Whether retail wrote `= 0` or chose other names
  is not known.
- **Client:** retail defines the buy panel's globals (`g_pZELabel`,
  `g_iZEKey`, `g_iZEClass`, `g_iZEUpgrade`, `g_pZEPanel`) in the object of
  `vgui_TeamFortressViewport.cpp`, sorted by their hash among
  `g_iPlayerClass`, `g_iUser1`, `g_iUser2` and `g_iTeamNumber`. The branch
  defines them in
  [`cl_dll/hlze_vgui_zepanel.cpp:26-33`](../../../blob/hlze_beta/cl_dll/hlze_vgui_zepanel.cpp#L26-L33),
  so they sit elsewhere, and no plain name fits retail's windows. Their
  names are ours.

### Other choices and guesses

| Where | What | Why, and what is open |
|---|---|---|
| `hl.dsp`, `cl_dll.dsp`, the nine files | The mod's file names, `hlze_` plus a name of ours | Retail's names aren't recorded. Where the server's five sit in the link order fits names without the prefix (see [What the code is](#what-the-code-is)). |
| [`dlls/ggrenade.cpp:494-505`](../../../blob/hlze_beta/dlls/ggrenade.cpp#L494-L505) | `CHandGrenade::AddToPlayer` defined at the end of `ggrenade.cpp` (`c7c1238`) | Retail has a 100-byte copy there and none in `handgrenade.obj`. Why the mod's text put it there is not known. |
| `dlls/hlze_babycrab.h`, `hlze_barnaclegun.h`, `hlze_claws.h` | The three weapon classes in headers included last (`c7c1238`) | Their inline `iItemSlot`, `Reload` and `UseDecrement` come at the end of each object, as in retail. Where retail's text declared the classes is not known. |
| [`dlls/hlze_barnaclegun.cpp:147-189`](../../../blob/hlze_beta/dlls/hlze_barnaclegun.cpp#L147-L189) and the claws' two copies | The weapons' copies of `crowbar.cpp`'s `FindHullIntersection`, as ordinary functions (`c7c1238`) | Retail emits the barnacle gun's copy although nothing calls it (576 bytes between `WeaponIdle` and `PrimaryAttack`), so it wasn't `static`; the claws' copies then come out in definition order. |
| `barney.cpp`, `scientist.cpp`, `headcrab.cpp`, `player.cpp`, `crowbar.cpp` | The order of the mod's functions in these files (`c7c1238`) | VC6 emits a file's functions in definition order, so this is retail's object order. |
| [`cl_dll/hlze_vgui_zepanel.h:65-111`](../../../blob/hlze_beta/cl_dll/hlze_vgui_zepanel.h#L65-L111) | `Highlight` and `Dim` with several statements per line | More lines mean more IL under `/Zi`, which changes what `__MsgFunc_BuyKey` inlines. |
| [`dlls/hgrunt.cpp`](../../../blob/hlze_beta/dlls/hgrunt.cpp) | Bodygroup 3, a spare-clip submodel per clip count | No shipped `hgrunt.mdl` has it (the beta's has groups 0 to 2; 1.0 to 1.1 have group 3 as "organs"), so its names are ours. |
| Throughout | Names of everything the binaries don't name | See [Names](#names). |

### Names

No PDB shipped (the debug record only names one) and no Linux server (the
archive lacks the `hl_i386.so` that `liblist.gam` names), so names come
from outside the code:

- the export tables: every entity name, and the class and member names in
  the server's 258 decorated Think, Touch and Use members;
- save-table strings: member names of the mod's classes and of the base
  classes;
- strings the code prints or the menus show, schedule names, sprites,
  sounds, and the models' sequence and event names;
- the mod's FGD from release 1.1 (spawnflag labels) and the mod's own 2008
  player guide (what each mutation does);
- the stock SDK, for code the mod copied.

A name counts as confirmed when one of those ties it to the code that uses
it (`9a3d91f`). Retail's spellings are kept: `Ressurect`, `feromone`,
`zomspit`, `Galluc`. Everything else, named from behaviour or after its
offset, carries a `// TODO:` comment at its declaration, 70 lines in all:
unconfirmed names, and for members known only by their offset, what the
code shows of them.

### `// sic` lines that keep retail's behaviour

One line keeps a retail oddity that steers nothing:

| Where | Retail behaviour |
|---|---|
| [`cl_dll/hud_redraw.cpp:233`](../../../blob/hlze_beta/cl_dll/hud_redraw.cpp#L233) | In software rendering the hallucination effect is replaced by the text "Swtich to OpenGL mode" |

That makes 19 lines that carry `sic` (`git grep -n -w sic hlze_beta`): this
one, the comments of five placeholders and of the left-out
`Game_GetOrientation`, and 12 on the steered lines in `FireBulletsPlayer`,
the three `PickupWeapon` functions, `Shotgun`, `LeapTouch`,
`CBreakable::TakeDamage`, `CBabyCrabGun::PrimaryAttack`, `CClaws::Fire` and
`__MsgFunc_T1Chckd`. The code of the five placeholders and of the 12 steered
lines is what [`HLZE_NO_SIC`](#building-without-the-stand-ins) leaves out.

### Preprocessor directives

Compiled code keeps no preprocessor directives, so every conditional in the
branch needs a source of its own.

- No project-wide `/D` was added. `hl.dsp`'s Profile configuration is SDK
  2.2b's own, without `CLIENT_WEAPONS`; `cl_dll.dsp` keeps SDK 2.1's flags.
  Seven server files have a `/Fp` of their own ([Build stand-ins](#build-stand-ins)).
- The conditionals the mod's code adds come with the SDK text it copied:
  `CHClaws`'s `UseDecrement` in `weapons.h` has the crowbar's
  `#if defined( CLIENT_WEAPONS )`, and `hlze_hclaws.cpp`, made from
  `crowbar.cpp`, has its two `#ifndef CLIENT_DLL` blocks. Neither macro is
  defined in the server, so they select nothing. The four new headers have
  include guards.
- Five of Valve's conditionals went with the code the mod replaced: the
  multiplayer tests in `CPython::SecondaryAttack` (the scope works in single
  player) and in the rocket ammo's `AddAmmo`, the event flags of the MP5's
  first fire function (a second bullet instead of the client event), the
  empty `#if 0` switch in `CZombie::SetYawSpeed`, and the
  `#if defined( CLIENT_WEAPONS )` block in `CBasePlayer::Restore`, which the
  server compiles to nothing either way.
- `HLZE_NO_SIC` is ours, not retail's: its `#ifndef` blocks in 14 files
  hold the stand-ins, and no project defines it
  ([Building without the stand-ins](#building-without-the-stand-ins)).
- No `#pragma` was added.

### Build stand-ins

The build reproduces history that the image records only in part.

| Where | What | Why | Evidence and status |
|---|---|---|---|
| [`dlls/hl.dsp`](../../../blob/hlze_beta/dlls/hl.dsp): `/Fp` for `client.cpp`, `effects.cpp`, `buttons.cpp`, `handgrenade.cpp`, `hlze_barnaclegun.cpp`, `hlze_babycrab.cpp` and `hlze_claws.cpp` | Each builds a `.pch` of its own (`8ebfadc`) | Retail emits these objects' header inlines where the IL cursor passes, as when a file creates the `.pch` from its own include list. In a full build they reuse a `.pch` of fewer headers, and the inlines land after the first function that needs them. | **Known:** those seven objects' order. **Stand-in:** the build history that left them without a usable `.pch`, which is not known. |
| [`tools/release/zombie-edition_server.py`](../tools/release/zombie-edition_server.py): 1 + 1,037 links | The PDB's link history | Retail gives only the PDB's creation time (signature) and the number of links (age 1038) | The 1,036 middle links at retail's link time are a stand-in: their times, and what was compiled between them, are unknown. `hl.pdb` itself is not part of the image. |
| The client's build history | One full build | The client has no debug record, so nothing dates its builds | With the stand-ins above, every client object's own functions sit in retail's order. |
| The machine | Wine 10.0 and the CD's `MSVCRT.DLL` | Stand in for the Windows system the mod was built on | The import lists point to a later runtime, such as Windows XP's; no stand-in found gives the client retail's kept copies under either sort ([What is left](#what-is-left)). |

**Known from retail, not stand-ins:** the tree's path and drive (from the
PDB record), the link times, the PDB's creation time and age, the compiler
and linker builds and the object counts (from the Rich header).

## How far it got

The work went in this order: the base, then functions, then the layout,
then the names. It was done from 2026-11-27 to 2026-12-01, with two more
functions on 2026-12-02 from what [1.0](zombie-edition-1.0.md) showed, and
the branch's history is a curated copy of it. [vc6-notes.md](vc6-notes.md) has the
compiler and linker rules this needed.

**Functions.** The mod's changes were written from the disassembly and
decompiled code, compiled, and compared with retail one function at a time,
file by file. "Game functions" are retail's functions outside the C
runtime; "matching" means byte for byte with addresses masked.

| Commit | Server: game functions matching | Client | What it added |
|---|---|---|---|
| `d6b8736` | 3,480 of 3,491 | all but `__MsgFunc_T1Chckd` | the mod's code |
| `848fd5e` | 3,488 of 3,491 | all | the stand-ins for code generation and in-object layout |
| `c7c1238` | 3,489 of 3,492 | all | the mod's functions in retail's object order; the barnacle gun's uncalled `FindHullIntersection`, which retail has |
| `8ebfadc` | 3,489 of 3,492 | all | the seven files' own `.pch`, the stand-ins in `cbase.h`, `plats.cpp` and `util.cpp`, `LeapTouch` at 98.5% |
| `81e3ee5` | 3,490 of 3,492 | all | `CBasePlayer::Jump` with 1.0's form of the scream test: `leap1.wav` played in both of its branches |
| `36b4a9b` | 3,491 of 3,492 | all | `CHeadCrab::LeapTouch` as in 1.0: the blood trace's direction in one statement (`65d58de`), and 17 unused locals |

**The files.** Release builds of each commit (the tree at
`E:\SIERRA\SDKNew`, the PDB's 1,038 links, retail's link times) had
retail's sizes, time stamps, Rich headers and debug record from the first.
Then the bytes that differ changed like this:

| Commit | Server: bytes differing | Client: bytes differing | What changed |
|---|---|---|---|
| `d6b8736` | 860,877 | 273,422 | The starting point. |
| `848fd5e` | 862,415 | 201,186 | Eight more server functions match; every client object's own functions in retail's order. The server's count barely moves, because its code still sits at shifted addresses. |
| `c7c1238` | 837,283 | 201,186 | The mod's server functions in retail's object order. The client is unchanged. |
| `8ebfadc` | 529,833 | 121,800 | All 237 server objects in retail's order (the seven files' own `.pch`, the `cbase.h` and `plats.cpp` stand-ins); the client's `.reloc` size retail's, and retail's kept copy in 51 of 52 folded groups. |
| `2f54248` | 529,799 | 121,641 | `9a3d91f`'s names moved `.bss` globals; `78f4c21` and `2f54248` change no code or data. |
| `5f5c7f1` | 514,486 | 121,641 | `CHeadCrab::Use` and `CRotDoor::RotDoorTouch` without `EXPORT`: the export table is retail's (528 names, not 530), and so are `.rdata`'s size and the export names' places. |
| `8539a74` | 514,486 | 121,641 | The stand-ins under `#ifndef HLZE_NO_SIC`. With the macro undefined, as the projects leave it, both DLLs are `5f5c7f1`'s byte for byte. |
| `36b4a9b` | 788,273 | 121,641 | `Jump` and `LeapTouch` match. `LeapTouch`'s old form was 16 bytes shorter and made up for the small inline functions placed elsewhere before it, so the 980 functions from `headcrab.obj` to `squeakgrenade.obj` sat at retail's addresses. At retail's size it puts them 16 bytes behind, and the server differs in more bytes. |

## What is left

**One server function.** `CBarney::FindWeapon`
([`barney.cpp:540-582`](../../../blob/hlze_beta/dlls/barney.cpp#L540-L582))
has retail's instructions, but six of them, in the `else` block that
reports a weapon as too high or too low with `ALERT`, get `eax`, `ecx` and
`edx` in another rotation. VC6 hands out those registers round robin in
the order it walks the blocks
([vc6-notes](vc6-notes.md#late-temporaries-round-robin)). Retail's
rotation is the one the `ALERT` block would get if it were walked before
the block that runs when `BuildRoute` succeeds, which comes before it in
the code. In each of
about 300 forms built (spellings, dead locals, block orders, other tests),
the two blocks are walked in the order they are emitted. The branch keeps
the closest form, which differs from retail in those six instructions
only.

**Server layout.** Every object is in retail's order, but `.text` is 32
bytes longer than retail's (16 at `8539a74`, where `LeapTouch` was shorter
than retail's): a few small inline functions (one to six bytes, for
example `CGib::ObjectCaps` in `combat.obj` and `CSqueak::SecondaryAttack`
in `squeakgrenade.obj`) placed elsewhere inside their objects, which
changes the padding between functions. Everything behind each of them
shifts.

**The client's kept copies.** Every client function compiles to retail's
code, and every object's own functions sit in retail's order. But LINK
folds identical functions, and the copy it keeps decides where code sits.
Counted by function rather than by object, our link keeps another copy
than retail's in 12 of the 59 folded functions whose kept copy the image
identifies: VGUI's `Dar<T>` template members in `ammo.obj`,
`CBaseEntity::IsAlive` in `hl_weapons.obj`, the `IsInWorld` and
`FBecomeProne` stubs of `hl_baseentity.obj`, and two VGUI handler stubs
that retail keeps in `vgui_ServerBrowser.obj` and `vgui_ClassMenu.obj`.
Retail's `Dar<T>` copies come from about six different instantiations,
ours from one block. With the CD's runtime no stand-in we could build moved
more than two of the twelve.

**The buy panel's globals.** Retail defines them in the viewport's object
([The `.bss` layout](#the-bss-layout)).

**The runtime under LINK.** Inside the import lists, our build has 2 of
KERNEL32's 74 server thunks, and 2 of USER32's 3, 2 of WINMM's 3, 57 of
`vgui.dll`'s 544 and 11 of KERNEL32's 65 client thunks at other places than
retail. With LINK on Wine's builtin `msvcrt.dll` instead (`VC6_CRT=wine`,
tried on 2026-12-01 with Wine 10.0), the server's list and the client's
USER32, WINMM and KERNEL32 lists come out in retail's order; 47 of
`vgui.dll`'s thunks still don't. On `2f54248` the server then differed in
11 fewer bytes. Windows XP SP3's `msvcrt.dll` (7.0.2600.5512, from the
Windows XP Mode disk image) breaks ties the same way: called directly on the
2,132 functions LINK sorts for folding and on 300 random arrays full of
equal keys, its `qsort` gives Wine's order every time. LINK itself doesn't
run on that DLL under Wine, which fails in the DLL's startup code. So
retail's linker probably ran on a later `msvcrt.dll` such as XP's, as
T2DEF's server and Survive in Catacombs 2's linkers did
([reproducing.md](reproducing.md#import-table-order)), which fits a machine
of 2008.

**The client's kept copies under that sort.** The same sort decides which
copy of identical functions LINK keeps. A model of LINK's folding, which on
a link with Wine's builtin gives LINK's order at all 2,132 places and LINK's
copy in all 61 folded groups, scored both sorts against the 59 folded
functions whose kept copy the image identifies:

| Client | CD's runtime | Wine's builtin and XP SP3's |
|---|---|---|
| With the current stand-ins | 47 | 40 |
| Without `HLZE_UtilStandIn` | 43 | 42 |
| ... and the best dead function anywhere | 49: 368, 384 or 752 bytes, in two places | 51: 48 bytes with 6 to 9 relocations or 96 with 6, after the last function LINK sorts |
| ... and a second one | no better | 52, at thousands of equally good places |

The dead functions searched have 16-byte sizes from 16 to 1,024 and at most
one relocation per 5 bytes. Neither sort reaches 59; the later one is two
functions closer, and what retail's dead code was is still not found. The
build stays on the CD's runtime, on which its stand-ins were fitted: on
Wine's builtin the client differs in 232,469 bytes.

The work on the open beta stopped on 2026-12-01 and went on with
[1.0](zombie-edition-1.0.md), whose `Jump` and `LeapTouch` came back to
this branch on 2026-12-02.

## Check it yourself

1. Check the archive and the retail files against the hashes in
   [The retail files](#the-retail-files):

   ```sh
   sha256sum ZombieEditionBeta.rar
   bsdtar -xf ZombieEditionBeta.rar
   sha256sum zombie/dlls/hl.dll zombie/cl_dlls/client.dll
   ```

2. Build and compare:

   ```sh
   RETAIL=$PWD/zombie VC_TOOLCHAINS=/path/to/toolchains \
       tools/release/zombie-edition.sh beta ../zombie ../zombie-build
   echo $?
   ```

   Expected: `differs from retail` for both DLLs, with the rebuilt SHA-256
   of [Status](#status), `cmp` reporting `788273 of 1114167 bytes differ`
   and `121641 of 413696 bytes differ`, and exit code 1. The server part
   prints a full build of 105 sources, link 1 of 1038 at 2008-03-29
   12:09:03 UTC and links 2 to 1038 at 2008-10-31 16:50:22 UTC.

3. Count the differing bytes per section. Use the paths of the built DLLs
   the script printed:

   ```sh
   cmp -l path/to/built/hl.dll zombie/dlls/hl.dll | awk '
       { o = $1 - 1
         if (o < 4096) s = "headers"; else if (o < 774144) s = ".text"
         else if (o < 897024) s = ".rdata"; else if (o < 1007616) s = ".data"
         else if (o < 1011712) s = ".idata"; else if (o < 1114112) s = ".reloc"
         else s = "debug record"
         n[s]++ }
       END { for (s in n) print s, n[s] }'
   cmp -l path/to/built/client.dll zombie/cl_dlls/client.dll | awk '
       { o = $1 - 1
         if (o < 4096) s = "headers"; else if (o < 266240) s = ".text"
         else if (o < 356352) s = ".rdata"; else if (o < 376832) s = ".data"
         else s = ".reloc"
         n[s]++ }
       END { for (s in n) print s, n[s] }'
   ```

   Expected, in some order: for `hl.dll` headers 2, `.text` 716979,
   `.rdata` 15037, `.data` 19985, `.idata` 8, `.reloc` 36262, and no line
   for the debug record; for `client.dll` headers 2, `.text` 103805,
   `.rdata` 3563, `.data` 104, `.reloc` 14167. `cmp` counts from 1, hence
   `$1 - 1`; the bounds are the sections' file offsets.

4. Look at the parts besides code with GNU binutils, on retail's files and
   on yours:

   ```sh
   TZ=UTC objdump -p hl.dll | grep -E 'Time/Date|format NB10'
   TZ=UTC objdump -p client.dll | grep -E 'Time/Date|format NB10'
   ```

   Expected for `hl.dll`, on both (objdump prints the signature's bytes in
   file order):

   ```
   Time/Date		Fri Oct 31 16:50:22 2008
   Time/Date stamp 		490b374e
   (format NB10 signature 5f31ee47 age 1038 pdb E:\SIERRA\SDKNew\dlls\Profilehl\hl.pdb)
   ```

   and for `client.dll` (no PDB line):

   ```
   Time/Date		Thu Oct 30 11:06:39 2008
   Time/Date stamp 		4909953f
   ```

The tools we used to compare partial matches are not in this repository: a
function matcher, a per-section image comparison, and the models of VC6's
lazy inline emission and LINK's folding sort. For the whole files, `cmp -l`
and the section bounds above show where they differ.
