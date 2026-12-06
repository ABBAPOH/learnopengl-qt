Project {
    CppStd {
        Depends { name: "Qt.core" }
        qbsModuleProviders: ["Qt"]
        // The CppStd item forces libc++ for every Clang. That matches Darwin.
        // Linux Clang must use libstdc++, the same library Qt and Conan use.
        Properties {
            condition: !qbs.targetOS.contains("darwin")
            cpp.cxxStandardLibrary: undefined
        }
        // qbs 3.4.0 compiles every cppm as -x c++. Clang then ignores
        // -fmodule-output for libstdc++'s std.cc, which is not a module extension.
        Properties {
            condition: qbs.toolchainType === "clang" && !qbs.targetOS.contains("darwin")
            cpp.cxxFlags: base.concat(["-x", "c++-module"])
        }
    }

    references: [
        "1.getting_started/1.getting_started.qbs",
        "2.lightning/2.lightning.qbs",
        "3.model_loading/3.model_loading.qbs",
        "4.advanced_opengl/4.advanced_opengl.qbs",
        "qt_modules/qt_modules.qbs",
        "shared/shared.qbs",
    ]
}
