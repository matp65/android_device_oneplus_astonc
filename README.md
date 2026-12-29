# AviumUI 17.2 for OnePlus Ace 3 (astonc)

This `AviumUI-17.2` tree targets OP5CF9L1, project 23801. It uses [avium-17.2](https://github.com/AviumUI/android_manifests/tree/avium-17.2), the QPR2 kernel and HALs from `cnb-q2`, and the product `avium_astonc`.

## Build

Start with a fresh checkout on an x86-64 Linux build host. The [kit](https://cnb.cool/oneclickvirt/android_local_manifests/-/tree/AviumUI-17.2) supplies the complete project list and stages the OplusParts and slider changes for AviumUI's LosHalShim during compilation.

```bash
git clone -b AviumUI-17.2 https://cnb.cool/oneclickvirt/android_local_manifests "$HOME/avium-17.2-manifests"
cd "$HOME/avium-17.2-manifests"
./build.sh astonc
```

After sync, run `./build.sh astonc --build-only` to rebuild. For a manual checkout with the same kit, apply its patch once from the Android source root before lunch.

```bash
git apply "$HOME/avium-17.2-manifests/patches/avium-17.2.patch"
source build/envsetup.sh
lunch avium_astonc-cp4a-userdebug
m -j8 bacon
```

The default build is unofficial Vanilla. Find the OTA in `out/target/product/astonc/AviumUI-17.2.*-astonc-*.zip`. Only use firmware and OTAs intended for OP5CF9L1.
