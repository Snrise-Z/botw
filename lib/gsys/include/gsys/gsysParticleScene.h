#pragma once

#include <basis/seadTypes.h>

namespace gsys {

// TODO: partial model. ParticleScene is owned by the particle manager.
class ParticleScene {
public:
    /* 0x000 */ u8 _00[0x240];
    /* 0x240 */ s32 mViewNum;
};

}  // namespace gsys
