module;

#include <camerawindow.h>

#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QOpenGLVertexArrayObject>

#include <memory>

export module stencil_testing;

export class Window : public CameraWindow
{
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
    QOpenGLVertexArrayObject m_cubeVao;
    QOpenGLVertexArrayObject m_planeVao;
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    std::unique_ptr<QOpenGLShaderProgram> m_singleColorProgram;
    std::unique_ptr<QOpenGLTexture> m_cubeTexture;
    std::unique_ptr<QOpenGLTexture> m_floorTexture;
};
