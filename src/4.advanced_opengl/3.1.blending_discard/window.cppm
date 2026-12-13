module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module blending_discard;

import std;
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
    QOpenGLBuffer m_cubeVbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLBuffer m_planeVbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLBuffer m_grassVbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLVertexArrayObject m_cubeVao;
    QOpenGLVertexArrayObject m_planeVao;
    QOpenGLVertexArrayObject m_grassVao;
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    std::unique_ptr<QOpenGLTexture> m_cubeTexture;
    std::unique_ptr<QOpenGLTexture> m_floorTexture;
    std::unique_ptr<QOpenGLTexture> m_grassTexture;
};
