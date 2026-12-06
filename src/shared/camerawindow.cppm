module;

#include "camera.h"

#include <memory>

export module camerawindow;

import basewindow;

export class CameraWindow : public BaseWindow
{
public:
    CameraWindow();

protected:
    void configureGL() override;

    std::unique_ptr<Camera> m_camera;
};

