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
        "mesh.h",
        "model.h",
        "model.cpp",
        "qtassimpio.h",
        "qtassimpio.cpp",
    ]
}
