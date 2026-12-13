module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module camerawindow;

import std;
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
