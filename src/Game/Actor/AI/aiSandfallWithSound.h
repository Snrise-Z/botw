#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace aal {
class ShapeSegment;
}

namespace uking::ai {

class SandfallWithSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandfallWithSound, ksys::act::ai::Ai)
public:
    explicit SandfallWithSound(const InitArg& arg);
    ~SandfallWithSound() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Moves the sound shape to the actor's position and stores the terrain height under it.
    void updateSoundPosOnTerrain();
    /// Keeps the sandfall and basin sounds playing and attaches the sound shape to them.
    void updateSandfallAndBasinSounds();
    /// Detaches the sound shape and fades out the sandfall and basin sounds.
    void fadeSandfallAndBasinSounds();

    aal::ShapeSegment* mShape = nullptr;         // 0x38
    xlink2::HandleSLink mSandfallHandle;         // 0x40
    xlink2::HandleSLink mBasinHandle;            // 0x50
    sead::Vector3f mPos = sead::Vector3f::zero;  // 0x60
};
KSYS_CHECK_SIZE_NX150(SandfallWithSound, 0x70);

}  // namespace uking::ai
