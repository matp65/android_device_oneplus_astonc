# Evolution X for OnePlus Ace 3 (astonc)

This cnb device tree targets OP5CF9L1, project 23801. It is based on [OnePlus12R-development seventeen](https://github.com/OnePlus12R-development/android_device_oneplus_astonc/tree/seventeen).

## Start a build

Use an x86-64 Linux Android build host with Git LFS, Repo, Python 3.10 or later and Git access to the private repositories. Run these commands outside any Android source checkout.

~~~bash
git clone -b cnb https://github.com/matp65/android_local_manifests.git "$HOME/12r-manifests"
cd "$HOME/12r-manifests"
./build.sh astonc
~~~

The launcher syncs the selected device and shared dependencies into `$HOME/android/cnb-astonc`, runs source checks and builds `lineage_astonc-cp2a-userdebug` with `m evolution`. After a successful sync, use `./build.sh astonc --build-only` for incremental builds.

See the [build guide](https://github.com/matp65/android_local_manifests/tree/cnb) for host setup, custom checkout paths, pinned revisions and test status. Use a separate source directory for each device. The other model requires its own firmware and vendor files.

## OplusParts on Evolution X cnb

The [pinned OplusParts revision](evolution.dependencies) uses `lineageos.health.HealthInterface` and links `org.lineageos.platform.internal` for bypass charging. CNB selects this project through the manifest kit's `projects.json`. Roomservice skips paths already in a manifest. If an existing checkout still pins the old OplusParts revision, use a fresh `--top` directory with the updated kit.

To check the module before a full build, run these commands from the synced Android source root.

~~~bash
source build/envsetup.sh
lunch lineage_astonc-cp2a-userdebug
m OplusParts
~~~
