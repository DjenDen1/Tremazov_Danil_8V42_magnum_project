#ifndef APP_H
#define APP_H

#include <Magnum/Platform/Sdl2Application.h>
#include <Magnum/Math/Matrix4.h>
#include <Magnum/Math/Vector2.h>
#include <Magnum/Math/Angle.h>
#include "Cube.h"

class App : public Magnum::Platform::Sdl2Application {
public:
    explicit App(const Arguments& arguments);

protected:
    void drawEvent() override;
    void keyPressEvent(KeyEvent& event) override;
    void mousePressEvent(MouseEvent& event) override;
    void mouseReleaseEvent(MouseEvent& event) override;
    void mouseMoveEvent(MouseMoveEvent& event) override;
    void viewportEvent(ViewportEvent& event) override;

private:
    Cube _cube;
    Magnum::Matrix4 _projection;
    Magnum::Vector2 _previousMousePos;
    bool _isRotating{false};

    Magnum::Deg _rotationSpeed{5.0f};
};

#endif // APP_H