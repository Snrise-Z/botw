#pragma once

#include <heap/seadDisposer.h>

// TODO
class Graphics {
    SEAD_SINGLETON_DISPOSER(Graphics)

public:
    Graphics();
    ~Graphics();

    void setRainRatio(float rain_ratio, float rain_intensity);
};
