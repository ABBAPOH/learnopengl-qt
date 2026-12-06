module;

#include "camera.h"

#include <QOpenGLFunctions_3_3_Core>

module camerawindow;

CameraWindow::CameraWindow()
    : m_camera(std::make_unique<Camera>())
{
    m_camera->setWindow(this);
}

void CameraWindow::configureGL()
{
    m_funcs->glEnable(GL_DEPTH_TEST);
}
