module;

#include <QtGui/qopengl.h>

module camerawindow;

import std;
import qt_opengl;

CameraWindow::CameraWindow()
    : m_camera(std::make_unique<Camera>())
{
    m_camera->setWindow(this);
}

void CameraWindow::configureGL()
{
    m_funcs->glEnable(GL_DEPTH_TEST);
}
