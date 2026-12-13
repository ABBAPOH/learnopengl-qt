module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module model_loading;

import std;
import qt_gui;
import qt_opengl;
import camerawindow;
import model;

export class Window : public CameraWindow
{
    Q_OBJECT
public:
    Window();
    ~Window() override;

protected:
    void initializeScene() override;
    void paintScene() override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void initializeShaders();
    void initializeModel();

private:
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    std::unique_ptr<Model> m_model;
};
