module;

#include <QOpenGLShaderProgram>
#include <QKeyEvent>

#include <memory>

import camerawindow;

class Model;

export module model_loading;

export class Window : public CameraWindow
{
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
