#pragma once

#include <basis/seadTypes.h>

namespace aal {

class Attenuator;

/// Owns the attenuators and attenuation components read from the audio resources.
class AttenuationMgr {
private:
    /* 0x00 */ u8 _0[0x90];

public:
    /* 0x90 */ Attenuator* mDefaultAttenuator;
};

}  // namespace aal
