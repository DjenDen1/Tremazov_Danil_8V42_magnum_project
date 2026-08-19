#ifndef CUBE_H
#define CUBE_H

#include <Magnum/GL/Mesh.h>
#include <Magnum/Math/Color.h>
#include <Magnum/Math/Matrix4.h>
#include <Magnum/Shaders/Phong.h>

class Cube {
public:
    Cube();

    void draw(const Magnum::Matrix4& projectionMatrix);

    void rotateX(Magnum::Rad angle);
    void rotateY(Magnum::Rad angle);
    void rotateZ(Magnum::Rad angle);
    void zoom(float factor);
    void reset();
    void toggleAutoRotate();

private:
    Magnum::GL::Mesh _mesh;
    Magnum::Shaders::Phong _shader;
    Magnum::Color3 _color;
    Magnum::Matrix4 _baseTransformation;
    Magnum::Matrix4 _rotation;
    float _scale{1.0f};
    bool _autoRotate{true};
};

#endif // CUBE_H