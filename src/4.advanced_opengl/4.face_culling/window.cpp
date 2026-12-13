module;

#include <QtGui/qopengl.h>

module face_culling;

import std;
import qt_core;
import qt_gui;
import qt_opengl;

Window::~Window()
{
    makeCurrent();
    m_cubeTexture.reset();
    m_floorTexture.reset();
    m_grassTexture.reset();
    doneCurrent();
}

void Window::initializeScene()
{
    m_funcs->glDepthFunc(GL_LESS);
    // m_funcs->glCullFace(GL_FRONT);

    initializeGeometry();
    initializeShaders();
    initializeTextures();
}

void Window::paintScene()
{
    m_funcs->glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    m_funcs->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_program->bind();
    m_program->setUniformValue("view", m_camera->view());
    m_program->setUniformValue("projection", m_camera->projection());

    m_funcs->glActiveTexture(GL_TEXTURE0);
    m_program->setUniformValue("ourTexture1", 0);

    // culling is global draw state, so toggle it around the closed meshes
    m_funcs->glEnable(GL_CULL_FACE);
    // m_funcs->glCullFace(GL_FRONT);
    // m_funcs->glFrontFace(GL_CW);
    m_cubeTexture->bind();
    {
        QOpenGLVertexArrayObject::Binder vaoBinder(&m_cubeVao);

        QMatrix4x4 model;
        model.translate(-1.0f, 0.0f, -1.0f);
        m_program->setUniformValue("model", model);
        m_funcs->glDrawArrays(GL_TRIANGLES, 0, 36);

        model.setToIdentity();
        model.translate(2.0f, 0.0f, 0.0f);
        m_program->setUniformValue("model", model);
        m_funcs->glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    m_cubeTexture->release();
    m_funcs->glDisable(GL_CULL_FACE);

    m_floorTexture->bind();
    {
        QOpenGLVertexArrayObject::Binder vaoBinder(&m_planeVao);
        m_program->setUniformValue("model", QMatrix4x4());
        m_funcs->glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    m_floorTexture->release();

    const QVector3D vegetation[] = {
        {-1.5f, 0.0f, -0.48f},
        { 1.5f, 0.0f,  0.51f},
        { 0.0f, 0.0f,  0.7f},
        {-0.3f, 0.0f, -2.3f},
        { 0.5f, 0.0f, -0.6f}
    };

    m_grassTexture->bind();
    {
        QOpenGLVertexArrayObject::Binder vaoBinder(&m_grassVao);
        for (const QVector3D &position : vegetation) {
            QMatrix4x4 model;
            model.translate(position);
            m_program->setUniformValue("model", model);
            m_funcs->glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }
    m_grassTexture->release();

    m_program->release();
}

void Window::initializeGeometry()
{
    // setup vertex data

    GLfloat vertices[] = {
        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // Bottom-left
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, // top-right
        0.5f, -0.5f, -0.5f,  1.0f, 0.0f, // bottom-right
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, // top-right
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // bottom-left
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // top-left
        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, // bottom-left
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // bottom-right
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // top-right
        0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // top-right
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, // top-left
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, // bottom-left
        // Left face
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // top-right
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f, // top-left
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // bottom-left
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // bottom-left
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, // bottom-right
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // top-right
        // Right face
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // top-left
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // bottom-right
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, // top-right
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // bottom-right
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // top-left
        0.5f, -0.5f,  0.5f,  0.0f, 0.0f, // bottom-left
        // Bottom face
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // top-right
        0.5f, -0.5f, -0.5f,  1.0f, 1.0f, // top-left
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // bottom-left
        0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // bottom-left
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, // bottom-right
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // top-right
        // Top face
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // top-left
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // bottom-right
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, // top-right
        0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // bottom-right
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // top-left
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f  // bottom-left
    };

    // texture coords above 1, together with GL_REPEAT, make the floor texture tile
    GLfloat planeVertices[] = {
        5.0f, -0.5f,  5.0f,  2.0f, 0.0f,
       -5.0f, -0.5f,  5.0f,  0.0f, 0.0f,
       -5.0f, -0.5f, -5.0f,  0.0f, 2.0f,

        5.0f, -0.5f,  5.0f,  2.0f, 0.0f,
       -5.0f, -0.5f, -5.0f,  0.0f, 2.0f,
        5.0f, -0.5f, -5.0f,  2.0f, 2.0f
    };

    GLfloat grassVertices[] = {
        0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
        0.0f, -0.5f,  0.0f,  0.0f,  0.0f,
        1.0f, -0.5f,  0.0f,  1.0f,  0.0f,

        0.0f,  0.5f,  0.0f,  0.0f,  1.0f,
        1.0f, -0.5f,  0.0f,  1.0f,  0.0f,
        1.0f,  0.5f,  0.0f,  1.0f,  1.0f
    };

    const auto setupMesh = [this](QOpenGLVertexArrayObject &vao, QOpenGLBuffer &vbo, const void *data, int size) {
        vao.create();
        QOpenGLVertexArrayObject::Binder vaoBinder(&vao);

        vbo.create();
        vbo.bind();
        vbo.setUsagePattern(QOpenGLBuffer::StaticDraw);
        vbo.allocate(data, size);

        m_funcs->glEnableVertexAttribArray(0);
        m_funcs->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), nullptr);

        m_funcs->glEnableVertexAttribArray(1);
        m_funcs->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), reinterpret_cast<GLvoid *>(3 * sizeof(GLfloat)));
        vbo.release();
    };

    setupMesh(m_cubeVao, m_cubeVbo, vertices, sizeof(vertices));
    setupMesh(m_planeVao, m_planeVbo, planeVertices, sizeof(planeVertices));
    setupMesh(m_grassVao, m_grassVbo, grassVertices, sizeof(grassVertices));
}

void Window::initializeShaders()
{
    m_program = std::make_unique<QOpenGLShaderProgram>();
    m_program->addShaderFromSourceFile(QOpenGLShader::Vertex, qStringFromRawData(u":/vshader.glsl"));
    m_program->addShaderFromSourceFile(QOpenGLShader::Fragment, qStringFromRawData(u":/fshader.glsl"));
    m_program->link();
}

void Window::initializeTextures()
{
    const auto loadTexture = [](const QString &path) {
        auto texture = std::make_unique<QOpenGLTexture>(QImage(path));
        texture->setWrapMode(QOpenGLTexture::Repeat);
        texture->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
        texture->setMagnificationFilter(QOpenGLTexture::Linear);
        return texture;
    };

    m_cubeTexture = loadTexture(qStringFromRawData(u":/marble.jpg"));
    m_floorTexture = loadTexture(qStringFromRawData(u":/metal.png"));

    m_grassTexture = loadTexture(qStringFromRawData(u":/grass.png"));
    m_grassTexture->setWrapMode(QOpenGLTexture::ClampToEdge);
}
