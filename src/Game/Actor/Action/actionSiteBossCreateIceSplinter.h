#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking {
class SiteBossChildActors;
}  // namespace uking

namespace uking::action {

class SiteBossCreateIceSplinter : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossCreateIceSplinter, ksys::act::ai::Action)
public:
    explicit SiteBossCreateIceSplinter(const InitArg& arg);
    ~SiteBossCreateIceSplinter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

protected:
    void calc_() override;

    /// Spawns the child device at @a index if the child device is not already being calculated,
    /// and records it in the created mask. Returns whether a child device was spawned.
    bool tryCreateChildDevice(uking::SiteBossChildActors& children, s32 index);

    // static_param at offset 0x20
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x30
    int* mIgnitionNum_d{};
    // 0x38: set once the ice splinter creation trigger has fired
    bool mIsTriggered{};
    // 0x3c: unused by the decompiled functions (only zero-initialised by the constructor)
    u32 _3c[3]{};
    // 0x48: bit mask of the ice splinter child devices that have been spawned
    u32 mCreatedMask{};
};

KSYS_CHECK_SIZE_NX150(SiteBossCreateIceSplinter, 0x50);

}  // namespace uking::action
