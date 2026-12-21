#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class GanonThrowTornado : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonThrowTornado, ksys::act::ai::Action)
public:
    explicit GanonThrowTornado(const InitArg& arg);
    ~GanonThrowTornado() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

    /// Returns the link to the parts actor the tornado of @a index is spawned from.
    virtual ksys::act::BaseProcLink& getTornadoPartsActor(s32 index) const;
    /// Returns the offset from the actor's transform at which the tornado of @a index appears.
    virtual const sead::Vector3f* getTornadoSpawnOffset(s32 index) const;

protected:
    void calc_() override;

    /// Spawns the tornado parts actor of @a index, aimed at the target with the initial velocity.
    void throwTornado(s32 index);

    // static_param at offset 0x20
    const float* mInitVelocity_s{};
    // static_param at offset 0x28
    const float* mCreateHeight_s{};
    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // static_param at offset 0x40
    const sead::Vector3f* mAppearOffset_s{};
    // dynamic_param at offset 0x48
    sead::SafeString mThrowPartsName_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x60
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x68: number of tornadoes thrown so far, which is also the index of the next tornado
    s32 mThrowCount = 0;
    // 0x6c: the actor's rotation, tracked so the tornado can be aimed at the target
    sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(GanonThrowTornado, 0x90);

}  // namespace uking::action
