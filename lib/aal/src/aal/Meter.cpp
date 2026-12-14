#include "aal/Meter.h"

#include "aal/Settings.h"
#include "aal/System.h"

namespace aal {

f32 Meter::toLength(f32 length) {
    return System::instance()->mSettings->mLengthPerMeter * length;
}

f32 Meter::toMeter(f32 length) {
    return length / System::instance()->mSettings->mLengthPerMeter;
}

// NON_MATCHING: only the registers holding the vector components and the metres-per-unit scale
// differ; the computed vector is identical.
sead::Vector3f Meter::toLength(const sead::Vector3f& vec) {
    return sead::Vector3f(vec.x * System::instance()->mSettings->mLengthPerMeter,
                          vec.y * System::instance()->mSettings->mLengthPerMeter,
                          vec.z * System::instance()->mSettings->mLengthPerMeter);
}

}  // namespace aal
