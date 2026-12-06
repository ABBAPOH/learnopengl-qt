module;

#include <memory>

export module camerawindow;

import basewindow;
import camera;

export class CameraWindow : public BaseWindow
{
public:
    CameraWindow();

protected:
    void configureGL() override;

    std::unique_ptr<Camera> m_camera;
};

