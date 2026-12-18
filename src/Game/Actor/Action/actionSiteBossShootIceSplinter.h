#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class SiteBossShootIceSplinter : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossShootIceSplinter, ksys::act::ai::Action)
public:
    explicit SiteBossShootIceSplinter(const InitArg& arg);
    ~SiteBossShootIceSplinter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

    /// The number of ice splinter slots that can be thrown.
    static constexpr s32 cNumSplinterLinks = 9;

    /// Hands the splinter in slot @a index its target position, target actor and initial velocity.
    void sendMessageToSplinterSlot(s32 index);

protected:
    void calc_() override;

    /// The throw data that is sent to one ice splinter child device actor.
    struct SplinterLinkEntry {
        // 0x00: position the splinter is thrown at
        sead::Vector3f mTargetPos;
        // 0x0c: alignment padding that keeps mTargetActor at 0x18; never read or written
        u8 _0c[0xc];
        // 0x18: link to the actor the splinter is thrown at
        ksys::act::BaseProcLink mTargetActor;
        // 0x28: initial velocity of the splinter
        f32 mInitVelocity = 0;
        // 0x30: name field of the throw message payload; sent empty
        sead::FixedSafeString<32> mName;
    };
    KSYS_CHECK_SIZE_NX150(SplinterLinkEntry, 0x68);

    /// Holds the throw data of every ice splinter slot.
    class SplinterLinks {
    public:
        SplinterLinks();

        SplinterLinkEntry mEntries[cNumSplinterLinks];
    };
    KSYS_CHECK_SIZE_NX150(SplinterLinks, 0x3a8);

    // static_param at offset 0x20
    const int* mThrowIdxOffset_s{};
    // static_param at offset 0x28
    const float* mInitVelocity_s{};
    // static_param at offset 0x30
    sead::SafeString mThrowASName_s{};
    // static_param at offset 0x40
    sead::SafeString mBindNodeName_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x60: set once the throw phase has started
    bool mThrowStarted = false;
    // 0x61: set while the throw animation is being started
    bool mThrowASStarting = false;
    // 0x62: while set, leave_() keeps the child devices instead of putting them to sleep
    bool mKeepChildDevices = false;
    // 0x64: number of splinter slots that have been sent so far
    s32 mSentCount = 0;
    // 0x68: throw data of the individual ice splinter slots
    SplinterLinks mSplinterLinks;
};

KSYS_CHECK_SIZE_NX150(SiteBossShootIceSplinter, 0x410);

}  // namespace uking::action
