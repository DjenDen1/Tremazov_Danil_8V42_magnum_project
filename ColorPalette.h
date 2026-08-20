#ifndef COLOR_PALETTE_H
#define COLOR_PALETTE_H

#include <Magnum/Magnum.h>
#include <Magnum/Math/Color.h>
#include <vector>
#include <cstddef>

class ColorPalette {
public:
    ColorPalette();

    Magnum::Color3 currentColor() const;
    void next();
    void previous();
    void select(std::size_t index);

private:
    std::vector<Magnum::Color3> _colors;
    std::size_t _currentIndex{0};
};

#endif // COLOR_PALETTE_H