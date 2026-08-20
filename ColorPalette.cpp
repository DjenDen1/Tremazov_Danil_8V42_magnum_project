#include "ColorPalette.h"

ColorPalette::ColorPalette() {
    _colors = {
        {0.8f, 0.5f, 0.1f}, 
        {0.2f, 0.7f, 0.3f}, 
        {0.2f, 0.5f, 0.9f}, 
        {0.9f, 0.2f, 0.4f}, 
        {0.8f, 0.8f, 0.2f}, 
        {0.6f, 0.3f, 0.8f}  
    };
}

Magnum::Color3 ColorPalette::currentColor() const {
    return _colors[_currentIndex];
}

void ColorPalette::next() {
    _currentIndex = (_currentIndex + 1) % _colors.size();
}

void ColorPalette::previous() {
    _currentIndex = (_currentIndex + _colors.size() - 1) % _colors.size();
}

void ColorPalette::select(std::size_t index) {
    if (index < _colors.size()) {
        _currentIndex = index;
    }
}