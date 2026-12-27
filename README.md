# Evolution X for OnePlus Ace 3 (astonc)

This cnb device tree targets OP5CF9L1, project 23801. It is based on [OnePlus12R-development seventeen](https://github.com/OnePlus12R-development/android_device_oneplus_astonc/tree/seventeen).

## Start a build

Use a prepared x86-64 Linux Android build host with Git, Git LFS, GitHub CLI, Repo, Python 3.10+ and the Android build dependencies. Use a separate checkout for each device. Your GitHub account needs read access to these three private repositories:

- `matp65/android_device_oneplus_astonc`
- `matp65/android_device_oneplus_sm8550-common`
- `matp65/android_packages_apps_OplusParts`

### Standalone build

The device tree and Evolution X roomservice supply the dependencies. No access to the private build kit is needed. Use Bash. Configure your Git name and email first if this is a new host.

~~~bash
gh auth login --hostname github.com --git-protocol https --web
gh auth setup-git --hostname github.com
git lfs install --skip-repo
for project in android_device_oneplus_astonc android_device_oneplus_sm8550-common android_packages_apps_OplusParts; do
    git ls-remote --exit-code "https://github.com/matp65/$project.git" refs/heads/cnb || break
done
~~~

Check that all three commands returned a commit before starting the download. From a new workspace, run the following commands.

~~~bash
mkdir -p "$HOME/android/evo-astonc"
cd "$HOME/android/evo-astonc"
repo init -u https://github.com/Evolution-X/manifest -b cnb --git-lfs
mkdir -p .repo/local_manifests
cat > .repo/local_manifests/astonc.xml <<'XML'
<manifest>
  <project path="device/oneplus/astonc" name="matp65/android_device_oneplus_astonc" remote="github-non-los" revision="refs/heads/cnb" />
</manifest>
XML
repo sync -c -j8 --no-clone-bundle --no-tags
python3 vendor/lineage/build/tools/roomservice.py lineage_astonc true
source build/envsetup.sh
lunch lineage_astonc-cp2a-userdebug
m -j8 evolution
~~~

Find the ZIP in `out/target/product/astonc/`. For later builds, run `repo sync -c -j8` to update the configured branches, then repeat the last three commands. Roomservice skips projects already registered in a manifest. Old XML entries pinned to a SHA keep that revision.

The device's `vendorsetup.sh` loads a wrapper for `m`. It temporarily applies the SurfaceFlinger ADFR patch from `device/oneplus/sm8550-common/patches` when needed. Sync `frameworks/base` to include the [upstream SystemUI charging changes](https://github.com/Evolution-X/frameworks_base/pull/140). Run `type m` after sourcing envsetup to confirm the function was loaded.

### Optional build kit

With access to the separate private build kit, you can instead build pinned revisions from outside the Android checkout.

~~~bash
git clone -b cnb https://github.com/matp65/android_local_manifests.git "$HOME/12r-manifests"
cd "$HOME/12r-manifests"
./build.sh astonc
~~~

For incremental builds use `./build.sh astonc --build-only`.

## OplusParts on Evolution X cnb

[The device dependencies](evolution.dependencies) follow `matp65/android_packages_apps_OplusParts` on `cnb`. The charging controls use `lineageos.health.HealthInterface` and `org.lineageos.platform.internal`. To build that module alone after lunch, run `m OplusParts`.

## OTA updates

Check `evolution.updater.uri` in `device.mk` before distributing a build. Independent builds need their own signing keys and a matching update feed. See [OTA.md](https://github.com/matp65/android_device_oneplus_sm8550-common/blob/cnb/OTA.md) for the feed and changelog settings.
