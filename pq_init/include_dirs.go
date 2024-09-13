package pq_init

import (
    "android/soong/android"
    "android/soong/cc"
    "strings"
)

func init() {
    android.RegisterModuleType("cc_pq_init", pqInitFactory)
}

func pqInitFactory() (android.Module) {
    module := cc.DefaultsFactory()
    android.AddLoadHook(module, pqInitDefaults)
    return module
}

func pqInitDefaults(ctx android.LoadHookContext) {
    type props struct {
        Include_dirs []string
    }
    p := &props{}
    p.Include_dirs = getIncludeDirs(ctx)
    ctx.AppendProperties(p)
}

func getIncludeDirs(ctx android.BaseContext) ([]string) {
    var dirs []string
    var soc string = getTargetSoc(ctx)
    dirs = append(dirs, "hardware/rockchip/libvisionpq/lib/Android/" + soc + "/include")
    return dirs
}

func getTargetSoc(ctx android.BaseContext) (string) {
    var platform string = strings.ToLower(ctx.AConfig().Getenv("TARGET_BOARD_PLATFORM"))
    if(platform == "") {
        platform = strings.ToLower(ctx.Config().VendorConfig("core_rockchip").String("platform"))
    }
    return platform
}
