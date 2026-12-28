# Synkaeon for OnePlus Ace 3 (astonc)

This `synkaeon-q2` device tree targets OP5CF9L1, project 23801. It is based on [OnePlus12R-development seventeen](https://github.com/OnePlus12R-development/android_device_oneplus_astonc/tree/seventeen).

## Start a build

Use a prepared x86-64 Linux Android build host with Git, Git LFS, Repo, Python 3.10+ and the Android build dependencies. Use a fresh QPR2 checkout for each device. Keep any previous Android checkout in its own directory.

### Standalone build

The device tree and Synkaeon roomservice supply the dependencies. Use Bash and configure your Git name and email first.

~~~bash
git lfs install --skip-repo
for project in android_device_oneplus_astonc android_device_oneplus_sm8550-common; do
    git ls-remote --exit-code "https://github.com/matp65/$project.git" refs/heads/synkaeon-q2 || break
done
git ls-remote --exit-code https://github.com/matp65/android_packages_apps_OplusParts.git refs/heads/cnb-q2
~~~

Check that all three commands returned a commit before starting the download. From a new workspace, run the following commands.

~~~bash
mkdir -p "$HOME/android/synkaeon-q2-manual-astonc"
cd "$HOME/android/synkaeon-q2-manual-astonc"
repo init -u https://github.com/Synkaeon/manifest -b cnb --git-lfs --depth=1
mkdir -p .repo/local_manifests
cat > .repo/local_manifests/astonc.xml <<'XML'
<manifest>
  <project path="device/oneplus/astonc" name="matp65/android_device_oneplus_astonc" remote="github-non-los" revision="refs/heads/synkaeon-q2" />
</manifest>
XML
repo sync -c -j8 --no-clone-bundle --no-tags
python3 vendor/lineage/build/tools/roomservice.py lineage_astonc true
source build/envsetup.sh
lunch lineage_astonc-cp4a-userdebug
m -j8 synk
~~~

Find the ZIP in `out/target/product/astonc/`. For later builds, run `repo sync -c -j8` to update the configured branches, then repeat the last three commands. Roomservice skips projects already registered in a manifest. Old XML entries pinned to a SHA keep that revision.

Synkaeon [`cnb`](https://github.com/Synkaeon/manifest/tree/cnb) includes [SurfaceFlinger ADFR support](https://github.com/Synkaeon/frameworks_native/blob/cnb/services/surfaceflinger/Android.bp) and [SystemUI charging support](https://github.com/Synkaeon/frameworks_base/blob/cnb/packages/SystemUI/res/values/synkaeon_config.xml). Build directly with `m`.

### Optional build kit

Run these commands outside the Android checkout to build pinned revisions.

~~~bash
git clone --depth=1 -b synkaeon-q2 https://github.com/matp65/android_local_manifests.git "$HOME/12r-manifests-synkaeon-q2"
cd "$HOME/12r-manifests-synkaeon-q2"
./build.sh astonc
~~~

For incremental builds use `./build.sh astonc --build-only`.

## OplusParts on Synkaeon

[The device dependencies](synkaeon.dependencies) follow `matp65/android_packages_apps_OplusParts` on `cnb-q2`. The charging controls use `lineageos.health.HealthInterface` and `org.lineageos.platform.internal`. To build that module alone after lunch, run `m OplusParts`.

## OTA updates

Check `synkaeon.updater.uri` in `device.mk` before distributing a build. Independent builds need their own signing keys and a matching update feed. See [OTA.md](https://github.com/matp65/android_device_oneplus_sm8550-common/blob/synkaeon-q2/OTA.md) for the feed and changelog settings.
