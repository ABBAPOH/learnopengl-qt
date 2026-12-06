import qbs

OpenGLApplication {
    Depends { name: "cameralib" }
    files: [
        "*.cpp",
        "*.cppm",
        "*.qrc",
    ]
}
