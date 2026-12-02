# Rebuilding Half-Life: Zombie Edition 1.0

Neither DLL rebuilds identical to retail yet: 244 of the server's
1,093,687 bytes differ, all in one function, and 207,848 of the client's
417,792. Needs the [shared steps](README.md) with the tree `vc6`, and
`bsdtar` (or any unzip) for the retail archive. Background:
[zombie-edition-1.0.md](../zombie-edition-1.0.md).

The branch `hlze_1.0.0` and its release script are in the fork
<https://github.com/anggaranothing/sdk-decomps-hlze>, not in
FWGS/sdk-decomps. In step 2 of the shared steps, clone the fork as `$MODS`:

```sh
git clone https://github.com/anggaranothing/sdk-decomps-hlze "$MODS"
```

1. Get the retail files (optional, for `cmp`): `ZombieEdition.zip` from
   <https://www.moddb.com/mods/half-life-zombie-edition/downloads/half-life-zombie-edition-10>
   into `$DL`. ModDB checks for a browser, so download it with one.

   ```sh
   sha256sum "$DL/ZombieEdition.zip"
   mkdir -p "$WORK/retail/zombie-edition-1.0"
   bsdtar -xf "$DL/ZombieEdition.zip" -C "$WORK/retail/zombie-edition-1.0"
   sha256sum "$WORK/retail/zombie-edition-1.0/zombie/dlls/hl.dll" "$WORK/retail/zombie-edition-1.0/zombie/cl_dlls/client.dll"
   ```

   ```
   c84b19584e36cea2fab3e51c280405c4b7793e6908da189bfeb0aae036d94e19  .../ZombieEdition.zip
   5b18fefea3d95e1ce916e6d4cee7ff8749a20a60ce8b04c6b25e8fa4484da4b1  .../dlls/hl.dll
   31678997b999fd796ae2ec5f4b2e817b22543362fb9d1d9225343f542dda5dc7  .../cl_dlls/client.dll
   ```

2. Check out the branch:

   ```sh
   git -C "$MODS" worktree add "$WORK/src/zombie-edition-1.0" hlze_1.0.0
   ```

3. Build and compare (about a quarter of an hour, most of it the server's
   1,127 links):

   ```sh
   cd "$MODS"
   RETAIL=$WORK/retail/zombie-edition-1.0/zombie tools/release/zombie-edition.sh 1.0 "$WORK/src/zombie-edition-1.0" "$WORK/build/zombie-edition-1.0"
   ```

   The server's LINK runs on Wine's builtin `msvcrt.dll`; the script sets
   that. As for the open beta, the server's sources sit at
   `E:\SIERRA\SDKNew`, and if the server stops at `link 1 of 1127` and LINK
   uses no CPU, stop it and run the command again with
   `FAKETIME_DISABLE_SHM=1` in front.

4. Expected: `differs from retail` for both DLLs, the server with SHA-256
   `601d0a22b3ae55b5404de6e5bec9a77964ac84bd6ef7ebc84789d5a9599842aa` and
   `244 of 1093687 bytes differ`, the client with SHA-256
   `79ada438f39cfcd545d3d77c70e0616cc2b386d7e475284a708f4a4874c5170c` and
   `207848 of 417792 bytes differ`. Exit code 1, because neither is
   identical.
