import qbs

GuiLibrary {
    Depends { name: "Qt.opengl" }
    name: "qt_modules"
    files: [
        "qt_gui.cppm",
        "qt_opengl.cppm",
    ]
}
