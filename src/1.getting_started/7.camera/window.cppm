module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module camera_example;

import std;
import qt_gui;
import qt_opengl;
import camerawindow;

export class Window : public CameraWindow
{
    Q_OBJECT
public:
    ~Window() override;

protected:
    void initializeScene() override;
    void paintScene() override;

private:
    void initializeGeometry();
    void initializeShaders();
    void initializeTextures();

private:
    QOpenGLBuffer m_vbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLVertexArrayObject m_vao;
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    std::unique_ptr<QOpenGLTexture> m_texture1;
    std::unique_ptr<QOpenGLTexture> m_texture2;
    std::vector<QVector3D> m_cubePositions;
};
