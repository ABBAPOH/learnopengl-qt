module;

#include <QtCore/qtmetamacros.h>

export module camerawindow;

import std;
import qt_core;
import basewindow;
import camera;

export class CameraWindow : public BaseWindow
{
    Q_OBJECT
public:
    CameraWindow();

protected:
    void configureGL() override;

    std::unique_ptr<Camera> m_camera;
};
