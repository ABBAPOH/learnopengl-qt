import qbs

GuiLibrary {
    Depends { name: "Qt.opengl" }
    Depends { name: "assimp" }
    name: "cameralib"
    files: [
        "basewindow.cpp",
        "basewindow.cppm",
        "camera.cpp",
        "camera.cppm",
        "camerawindow.cpp",
        "camerawindow.cppm",
        "mesh.cpp",
        "mesh.cppm",
        "model.cpp",
        "model.cppm",
        "qtassimpio.cpp",
        "qtassimpio.cppm",
    ]
}
