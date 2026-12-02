# Rebuilding Half-Life: Zombie Edition (open beta)

Neither DLL rebuilds identical to retail yet: 788,273 of the server's
1,114,167 bytes differ, and 121,641 of the client's 413,696. Needs the
[shared steps](README.md) with the tree `vc6`, and `bsdtar` for the retail
archive. Background: [zombie-edition.md](../zombie-edition.md).

The branch `hlze_beta` and its release script are in the fork
<https://github.com/anggaranothing/sdk-decomps-hlze>, not in
FWGS/sdk-decomps. In step 2 of the shared steps, clone the fork as `$MODS`:

```sh
git clone https://github.com/anggaranothing/sdk-decomps-hlze "$MODS"
```

1. Get the retail files (optional, for `cmp`): `ZombieEditionBeta.rar` from
   <https://www.moddb.com/mods/half-life-zombie-edition/downloads/zombie-edition-open-beta-version>
   into `$DL`. ModDB checks for a browser, so download it with one. 7-Zip
   can't unpack this RAR file; `bsdtar` can:

   ```sh
   sha256sum "$DL/ZombieEditionBeta.rar"
   mkdir -p "$WORK/retail/zombie-edition"
   bsdtar -xf "$DL/ZombieEditionBeta.rar" -C "$WORK/retail/zombie-edition"
   sha256sum "$WORK/retail/zombie-edition/zombie/dlls/hl.dll" "$WORK/retail/zombie-edition/zombie/cl_dlls/client.dll"
   ```

   ```
   4416dde08653cb94f9249fc8a7232f2d33fa3947db53f2bbfed5fa42763cc081  .../ZombieEditionBeta.rar
   cc5392d7f5b575965e1e53b69545d60361078a677bc634ec577eca5b9aab9011  .../dlls/hl.dll
   03f074b91af4bcb7b03f446949eeac801b0580622df2eb4501a546916971d4cc  .../cl_dlls/client.dll
   ```

2. Check out the branch:

   ```sh
   git -C "$MODS" worktree add "$WORK/src/zombie-edition" hlze_beta
   ```

3. Build and compare (about a quarter of an hour, most of it the server's
   1,038 links):

   ```sh
   cd "$MODS"
   RETAIL=$WORK/retail/zombie-edition/zombie tools/release/zombie-edition.sh beta "$WORK/src/zombie-edition" "$WORK/build/zombie-edition"
   ```

   The server's sources sit at `E:\SIERRA\SDKNew`, retail's path: drive
   `E:` of the prefix copy in the build folder. If the server stops at
   `link 1 of 1038` and LINK uses no CPU, stop it and run the command
   again with `FAKETIME_DISABLE_SHM=1` in front: with Debian's libfaketime
   0.9.10 we needed it.

4. Expected: `differs from retail` for both DLLs, the server with SHA-256
   `3d9480520b6172f2906ae6104c30b6c9d6b8aecda32aab0de69db843dcb1885e` and
   `788273 of 1114167 bytes differ`, the client with SHA-256
   `455a9e8342a08b9fb5ef5c045edc2108e883b3bee1d74795ade6a372469a32c6` and
   `121641 of 413696 bytes differ`. Exit code 1, because neither is
   identical.
