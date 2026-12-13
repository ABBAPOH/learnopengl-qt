module;

#include <QtCore/qlist.h>
#include <QtCore/qobjectdefs.h>

export module basewindow;

import qt_gui;
import qt_opengl;

export class BaseWindow : public QOpenGLWindow
{
    Q_OBJECT
public:
    BaseWindow();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;

    virtual void configureGL();
    virtual void initializeScene() = 0;
    virtual void paintScene() = 0;

    void toggleFullScreen();

    QOpenGLFunctions_3_3_Core *m_funcs {nullptr};
};
