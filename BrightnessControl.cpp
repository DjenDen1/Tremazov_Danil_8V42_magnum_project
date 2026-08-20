#include "BrightnessControl.h"

BrightnessControl::BrightnessControl(float initial, float step, float min, float max)
    : _value{initial}, _step{step}, _min{min}, _max{max} {}

void BrightnessControl::increase() {
    _value += _step;
    if (_value > _max) _value = _max;
}

void BrightnessControl::decrease() {
    _value -= _step;
    if (_value < _min) _value = _min;
}

float BrightnessControl::value() const {
    return _value;
}

