# AviumUI for OnePlus Ace 3 (astonc)

This tree targets OP5CF9L1, project 23801. The `AviumUI-seventeen` branch follows the non-QPR2 `cnb` hardware baseline and the [AviumUI avium-17 manifest](https://github.com/AviumUI/android_manifests/tree/avium-17).

## Build

Use a fresh x86-64 Linux checkout. The [manifest kit](https://cnb.cool/oneclickvirt/android_local_manifests/-/tree/AviumUI-seventeen) supplies the complete device, kernel, hardware, OplusParts and vendor projects. Roomservice alone cannot resolve these GitHub and GitLab owners.

```bash
git clone -b AviumUI-seventeen https://cnb.cool/oneclickvirt/android_local_manifests "$HOME/avium-manifests"
cd "$HOME/avium-manifests"
./build.sh astonc
```

After sync, use `./build.sh astonc --build-only` for incremental builds. For a manual build in a fully synced AviumUI tree, run the following in the Android source root.

```bash
source build/envsetup.sh
source vendor/lineage/vars/aosp_target_release
lunch lineage_astonc-${aosp_target_release}-userdebug
m -j8 bacon
```

The output is `out/target/product/astonc/AviumUI-*-astonc-*.zip`. The default build is unofficial Vanilla. No custom OTA server is configured. Check the upstream release and vendor version before distributing a build. The current `avium-17` manifest still selects some `avium-16.2` projects.
