import qbs

OpenGLApplication {
    Depends { name: "cameralib" }
    files: [
        "main.cpp",
        "window.cpp",
        "window.cppm",
        "resources.qrc",
    ]
}
