#pragma once

#include <math/seadVector.h>
#include <nn/gfx/gfx_ResTextureData.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"
#include "KingSystem/World/worldWindState.h"

namespace ksys::world {

class Wind;

// TODO
class WindMgr : public Job {
    SEAD_RTTI_OVERRIDE(WindMgr, Job)
public:
    WindMgr();
    ~WindMgr() override;

    JobType getType() const override { return JobType::Wind; }

    /// Returns the texture data that should be used for wind effects.
    nn::gfx::ResTextureData* getWindTexture();

private:
    Wind* mWind;                              // 0x20
    u8 mFlags;                                // 0x28
    f32 mWindSpeed;                           // 0x2c
    f32 mWindTime;                            // 0x30
    sead::Vector3f mWindDirection;            // 0x34
    sead::Vector3f mManualWindDirection;      // 0x40
    f32 mManualWindSpeed;                     // 0x4c
    f32 mWindDirX;                            // 0x50
    f32 mWindDirZ;                            // 0x54
    f32 mPrevWindDirX;                        // 0x58
    f32 mPrevWindDirZ;                        // 0x5c
    f32 mGustStrength;                        // 0x60
    f32 mGustTimer;                           // 0x64
    f32 mSmoothedGust;                        // 0x68
    f32 mGustAccumulated;                     // 0x6c
    WindState mWindState;                     // 0x70
    nn::gfx::ResTextureData mDefaultTexture;  // 0x98
};
KSYS_CHECK_SIZE_NX150(WindMgr, 0x138);

}  // namespace ksys::world
