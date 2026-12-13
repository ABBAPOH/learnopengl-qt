module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module triangle;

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

    QOpenGLBuffer m_vbo {QOpenGLBuffer::VertexBuffer};
    QOpenGLVertexArrayObject m_vao;
    std::unique_ptr<QOpenGLShaderProgram> m_program;
};
