module;

#include <QtOpenGL/QOpenGLBuffer>
#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include <QtOpenGL/QOpenGLShader>
#include <QtOpenGL/QOpenGLShaderProgram>
#include <QtOpenGL/QOpenGLTexture>
#include <QtOpenGL/QOpenGLVertexArrayObject>
#include <QtOpenGL/QOpenGLVersionFunctionsFactory>
#include <QtOpenGL/QOpenGLWindow>

export module qt_opengl;

export import qt_gui;

export using ::QOpenGLBuffer;
export using ::QOpenGLFunctions_3_3_Core;
export using ::QOpenGLShader;
export using ::QOpenGLShaderProgram;
export using ::QOpenGLTexture;
export using ::QOpenGLVertexArrayObject;
export using ::QOpenGLVersionFunctionsFactory;
export using ::QOpenGLWindow;
