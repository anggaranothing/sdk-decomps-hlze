# Rebuilding Half-Life: Zombie Edition 1.01 and 1.1

The server rebuilds identical to retail; the client doesn't yet: 157,218
of its 421,888 bytes differ. Version 1.1 ships these same two DLLs. Needs the
[shared steps](README.md) with the tree `vc6`, and `bsdtar` for the retail
archive. Background: [zombie-edition-1.01.md](../zombie-edition-1.01.md).

The branch `hlze_1.0.1` and its release script are in the fork
<https://github.com/anggaranothing/sdk-decomps-hlze>, not in
FWGS/sdk-decomps. In step 2 of the shared steps, clone the fork as `$MODS`:

```sh
git clone https://github.com/anggaranothing/sdk-decomps-hlze "$MODS"
```

1. Get the retail files (optional, for `cmp`): `ZombieEdition1_01.rar` from
   <https://www.moddb.com/mods/half-life-zombie-edition/downloads/zombie-edition-hotfix-to-101>
   into `$DL` (1.1's `ZombieEd11.rar` holds the same DLLs). ModDB checks
   for a browser, so download it with one.

   ```sh
   sha256sum "$DL/ZombieEdition1_01.rar"
   mkdir -p "$WORK/retail/zombie-edition-1.01"
   bsdtar -xf "$DL/ZombieEdition1_01.rar" -C "$WORK/retail/zombie-edition-1.01"
   sha256sum "$WORK/retail/zombie-edition-1.01/zombie/dlls/hl.dll" "$WORK/retail/zombie-edition-1.01/zombie/cl_dlls/client.dll"
   ```

   ```
   8cf043f6aa04fd3be38e356740f1cd91f8733eafa6f967b750b5f5986cdf90db  .../ZombieEdition1_01.rar
   0b1cbc9788f513626b3e45c5e9ca1d1bf5148f77d90665b85b868919deb506d7  .../dlls/hl.dll
   3eac040e7096ce7b1a51fc76c4b44e1fcbb36b38135e37fea8de4d547a1e6925  .../cl_dlls/client.dll
   ```

2. Check out the branch:

   ```sh
   git -C "$MODS" worktree add "$WORK/src/zombie-edition-1.01" hlze_1.0.1
   ```

3. Build and compare (about a quarter of an hour, most of it the server's 1,159
   links):

   ```sh
   cd "$MODS"
   RETAIL=$WORK/retail/zombie-edition-1.01/zombie tools/release/zombie-edition.sh 1.01 "$WORK/src/zombie-edition-1.01" "$WORK/build/zombie-edition-1.01"
   ```

   The server's LINK runs on Wine's builtin `msvcrt.dll`; the script sets
   that. As for the open beta, the server's sources sit at
   `E:\SIERRA\SDKNew`, and if the server stops at `link 1 of 1159` and LINK
   uses no CPU, stop it and run the command again with
   `FAKETIME_DISABLE_SHM=1` in front.

4. Expected: the server `identical to retail`, SHA-256
   `0b1cbc9788f513626b3e45c5e9ca1d1bf5148f77d90665b85b868919deb506d7`, and
   `cmp` reporting `no difference`; the client `differs from retail`,
   SHA-256 `818874f88f7879d970baf0dbb4c660ecd7c5e2cbadd4e2fe129174edb2dc2194`,
   and `157218 of 421888 bytes differ`. Exit code 1, because the client is
   not identical.
