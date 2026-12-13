#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

/// Creates an xlink effect at the position of a sandworm bone when a state is entered.
class XLinkCreateForSandworm : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(XLinkCreateForSandworm, OnStateXLinkCreate)
public:
    explicit XLinkCreateForSandworm(const InitArg& arg);
    ~XLinkCreateForSandworm() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// Emits the effect at the actor's position, or at the position of the configured bone.
    void updateEmitterPosition();

    /* 0x78 */ const s32* mPosType{};
    /* 0x80 */ sead::SafeString mBoneKey;
    /* 0x90 */ gsys::BoneAccessKeyEx mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(XLinkCreateForSandworm, 0xc8);

}  // namespace uking::behavior
