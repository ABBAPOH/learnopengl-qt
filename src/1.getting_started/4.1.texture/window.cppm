module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>
#include <QtGui/qopengl.h>

export module texture;

import std;
import qt_opengl;
import basewindow;

export class Window : public BaseWindow
{
    Q_OBJECT
protected:
    void initializeScene() override;
    void paintScene() override;

private:
    void initializeGeometry();
    void initializeShaders();
    void initializeTextures();

    QOpenGLBuffer m_vbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLBuffer m_ibo {QOpenGLBuffer::IndexBuffer};
    QOpenGLVertexArrayObject m_vao;
    std::unique_ptr<QOpenGLShaderProgram> m_program;
    GLuint m_texture {0};
};
