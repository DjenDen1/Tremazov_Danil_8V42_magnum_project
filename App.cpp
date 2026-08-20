#include "App.h"

#include <Magnum/GL/DefaultFramebuffer.h>
#include <Magnum/GL/Renderer.h>
#include <Magnum/Math/Color.h>

using namespace Magnum;
using namespace Magnum::Math::Literals;

App::App(const Arguments& arguments) :
    Platform::Sdl2Application{arguments, Configuration{}
        .setTitle("Magnum CUBE ")
        .setSize({800, 600})}
{
    GL::Renderer::enable(GL::Renderer::Feature::DepthTest);
    GL::Renderer::enable(GL::Renderer::Feature::FaceCulling);
    GL::Renderer::setClearColor(Color4{0.1f, 0.1f, 0.2f, 1.0f});

    _projection = Matrix4::perspectiveProjection(
        35.0_degf, Vector2{windowSize()}.aspectRatio(), 0.01f, 100.0f
    ) * Matrix4::translation(Vector3::zAxis(-5.0f));
}

void App::drawEvent() {
    GL::defaultFramebuffer.clear(
        GL::FramebufferClear::Color | GL::FramebufferClear::Depth);

    _cube.draw(_projection);

    swapBuffers();
    redraw();
}

void App::keyPressEvent(KeyEvent& event) {
    switch(event.key()) {

        case KeyEvent::Key::W: _cube.rotateX(-_rotationSpeed); break;
        case KeyEvent::Key::S: _cube.rotateX(_rotationSpeed); break;
        case KeyEvent::Key::A: _cube.rotateY(-_rotationSpeed); break;
        case KeyEvent::Key::D: _cube.rotateY(_rotationSpeed); break;
        case KeyEvent::Key::Q: _cube.rotateZ(_rotationSpeed); break;
        case KeyEvent::Key::E: _cube.rotateZ(-_rotationSpeed); break;

        case KeyEvent::Key::Plus:
        case KeyEvent::Key::Equal: _cube.zoom(1.1f); break;
        case KeyEvent::Key::Minus: _cube.zoom(0.9f); break;
        case KeyEvent::Key::Space: _cube.toggleAutoRotate(); break;
        case KeyEvent::Key::R:     _cube.reset(); break;

        case KeyEvent::Key::C:     _cube.nextColor(); break;     
        case KeyEvent::Key::Z:     _cube.previousColor(); break; 

        case KeyEvent::Key::Up:
            _rotationSpeed += 1.0_degf;
            if(_rotationSpeed > 40.0_degf) _rotationSpeed = 40.0_degf;
            break;

        case KeyEvent::Key::Down:
            _rotationSpeed -= 1.0_degf;
            if(_rotationSpeed < 1.0_degf) _rotationSpeed = 1.0_degf;
            break;

        case KeyEvent::Key::One:   _cube.setColorIndex(0); break;
        case KeyEvent::Key::Two:   _cube.setColorIndex(1); break;
        case KeyEvent::Key::Three: _cube.setColorIndex(2); break;
        case KeyEvent::Key::Four:  _cube.setColorIndex(3); break;
        case KeyEvent::Key::Five:  _cube.setColorIndex(4); break;
        case KeyEvent::Key::Six:   _cube.setColorIndex(5); break;

        case KeyEvent::Key::PageUp:   _cube.increaseBrightness(); break;
        case KeyEvent::Key::PageDown: _cube.decreaseBrightness(); break;

        default: return;
    }

    event.setAccepted();
    redraw();
}

void App::mousePressEvent(MouseEvent& event) {
    if (event.button() != MouseEvent::Button::Left) return;
    _isRotating = true;
    _previousMousePos = Vector2{event.position()};
    event.setAccepted();
}

void App::mouseReleaseEvent(MouseEvent& event) {
    if (event.button() != MouseEvent::Button::Left) return;
    _isRotating = false;
    event.setAccepted();
}

void App::mouseMoveEvent(MouseMoveEvent& event) {
    if (!_isRotating || !event.buttons()) return;

    const Vector2 currentPos{event.position()};
    const Vector2 delta = 3.0f * (currentPos - _previousMousePos) / Vector2{windowSize()};

    _cube.rotateX(Rad{delta.y()});
    _cube.rotateY(Rad{delta.x()});

    _previousMousePos = currentPos;
    event.setAccepted();
}

void App::viewportEvent(ViewportEvent& event) {
    GL::defaultFramebuffer.setViewport({{}, event.framebufferSize()});
    _projection = Matrix4::perspectiveProjection(
        35.0_degf, Vector2{event.windowSize()}.aspectRatio(), 0.01f, 100.0f
    ) * Matrix4::translation(Vector3::zAxis(-5.0f));
}