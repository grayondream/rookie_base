set_languages("c++20")
add_rules("mode.debug", "mode.release")
set_warnings("all", "extra", "pedantic")
set_encodings("utf-8")
set_rundir("$(projectdir)")

add_requires("spdlog v1.17.0", {configs = {header_only = true}})
add_requires("magic_enum v0.10.0")
add_requires("gtest v1.17.0")

target("rookie_base")
    set_kind("static")
    add_includedirs("src", {public = true})
    add_includedirs("thirdparty/modern-uuid/inc")
    add_defines("MUUID_BUILDING_MUUID=1")
    add_packages("spdlog", "magic_enum")
    add_cxflags("-fPIC")
    add_files(
        "src/**.cpp",
        "thirdparty/modern-uuid/src/uuid.cpp",
        "thirdparty/modern-uuid/src/clocks.cpp",
        "thirdparty/modern-uuid/src/node_id.cpp",
        "thirdparty/modern-uuid/src/random_generator.cpp",
        "thirdparty/modern-uuid/src/external/md5.c",
        "thirdparty/modern-uuid/src/external/sha1.c")
    add_headerfiles("src/**.h", {rootdir = "src"})
    set_prefixdir("/", {includedir = "include", libdir = "libs"})
    if is_plat("windows") and is_toolchain("mingw") then
        add_syslinks("iphlpapi")
    elseif is_plat("solaris") or is_plat("illumos") then
        add_syslinks("socket")
    end

target("rookie_base_tests")
    set_kind("binary")
    add_deps("rookie_base")
    add_includedirs("src", {public = true})
    add_includedirs("tests", {public = true})
    add_packages("gtest", "magic_enum")
    add_syslinks("pthread")
    add_files("tests/**.cpp")
    on_install(function (target)
    end)
