# Evolution X for OnePlus Ace 3 (astonc)

This cnb device tree targets OP5CF9L1, project 23801. It is based on [OnePlus12R-development seventeen](https://github.com/OnePlus12R-development/android_device_oneplus_astonc/tree/seventeen).

From a clean, synced Evolution X `cnb` checkout with Git LFS enabled, run:

~~~bash
mkdir -p .repo/local_manifests
cat > .repo/local_manifests/astonc.xml <<'XML'
<manifest>
  <project path="device/oneplus/astonc" name="matp65/android_device_oneplus_astonc" remote="github-non-los" revision="refs/heads/cnb" />
</manifest>
XML
repo sync device/oneplus/astonc
vendor/lineage/build/tools/roomservice.py lineage_astonc true
source build/envsetup.sh
lunch lineage_astonc-cp2a-userdebug
m evolution
~~~
