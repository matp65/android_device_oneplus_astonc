# Evolution X cnb uses build/soong/bin/m. Resolve the common tree after lunch.
function m() {
    case ${TARGET_PRODUCT:-} in
        lineage_aston|lineage_astonc)
            local top
            top=$(gettop) || return 1
            python3 "$top/device/oneplus/sm8550-common/patches/apply.py" "$top" "$@"
            ;;
        *) command m "$@" ;;
    esac
}
