#include "aal/Decibel.h"

#include <math/seadMathCalcCommon.h>

namespace aal {

f32 Decibel::toVolume(f32 decibel) {
    if (decibel < -90.309f)
        return 0.0f;

    return sead::Mathf::pow(10.0f, decibel * 0.05f);
}

f32 Decibel::toDecibel(f32 volume) {
    if (volume > 0.0f)
        return sead::Mathf::log10(volume) * 20.0f;

    return -90.4f;
}

f32 Decibel::toDecibelTable(f32 value) {
    if (value <= 0.0f)
        return -9030.9f;

    return sead::Mathf::log10(value) * 2000.0f;
}

// NON_MATCHING: the temporary result of the multiplication is kept in a different callee-saved
// floating-point register; the instruction sequence is otherwise identical.
f32 Decibel::toVolumeTable(f32 value) {
    if (value < -9030.899f)
        return 0.0f;

    return sead::Mathf::expTable(value * 0.0005f * sead::Mathf::logTable(10.0f));
}

}  // namespace aal
