#include "Cube.h"

#include <Magnum/MeshTools/Compile.h>
#include <Magnum/Primitives/Cube.h>
#include <Magnum/Trade/MeshData.h>
#include <Magnum/Math/Angle.h>

using namespace Magnum;
using namespace Magnum::Math::Literals;

Cube::Cube() {
    _mesh = MeshTools::compile(Primitives::cubeSolid());
    _color = Color3{0.8f, 0.5f, 0.1f};
    _baseTransformation = Matrix4::rotationX(30.0_degf) * 
                          Matrix4::rotationY(40.0_degf);
    _rotation = Matrix4::rotationY(0.0_degf);
}

void Cube::draw(const Matrix4& projectionMatrix) 
{
 Matrix4 transformation = _rotation * _baseTransformation * Matrix4::scaling(Vector3{_scale});
    const Vector3 lightPositions[] = {Vector3{-3.0f, 3.0f, 3.0f}};

    const float b = _brightness.value();

    _shader
        .setLightPositions(lightPositions)
        .setDiffuseColor(_palette.currentColor()*b)
        .setAmbientColor(Color3{0.2f, 0.1f, 0.1f}*b)
        .setTransformationMatrix(transformation)
        .setNormalMatrix(transformation.normalMatrix())
        .setProjectionMatrix(projectionMatrix)
        .draw(_mesh);
}

void Cube::rotateX(Rad angle) { _rotation = Matrix4::rotationX(angle) * _rotation; }
void Cube::rotateY(Rad angle) { _rotation = Matrix4::rotationY(angle) * _rotation; }
void Cube::rotateZ(Rad angle) { _rotation = Matrix4::rotationZ(angle) * _rotation; }

void Cube::zoom(float factor) {
    _scale *= factor;
    if (_scale < 0.1f) _scale = 0.1f;
    if (_scale > 5.0f) _scale = 5.0f;
}

void Cube::reset() {
    _rotation = Matrix4::rotationY(0.0_degf);
    _scale = 1.0f;
}

void Cube::toggleAutoRotate() { _autoRotate = !_autoRotate; }

void Cube::nextColor() {_palette.next(); }
void Cube::previousColor() {_palette.previous();}
void Cube::setColorIndex(std::size_t index) { _palette.select(index); }

void Cube::increaseBrightness() { _brightness.increase(); }
void Cube::decreaseBrightness() { _brightness.decrease(); }