#ifndef BRIGHTNESS_CONTROL_H
#define BRIGHTNESS_CONTROL_H

class BrightnessControl {
public:
    BrightnessControl(float initial = 1.0f, float step = 0.1f, float min = 0.1f, float max = 3.0f);

    void increase();
    void decrease();
    float value() const;

private:
    float _value;
    float _step;
    float _min;
    float _max;
};

#endif // BRIGHTNESS_CONTROL_H