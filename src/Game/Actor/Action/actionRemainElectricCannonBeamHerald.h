#pragma once

#include <container/seadListImpl.h>
#include <xlink2/xlink2HandleELink.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

class RemainElectricCannonBeamHerald : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RemainElectricCannonBeamHerald, ksys::act::ai::Action)
public:
    explicit RemainElectricCannonBeamHerald(const InitArg& arg);
    ~RemainElectricCannonBeamHerald() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// The effects that are spawned while something is locked on to the herald.
    class LockOnEffects {
    public:
        /// Spawns the lock-on effects.
        void start(ksys::act::Actor* actor);
        /// Fades the lock-on effects.
        void fade(ksys::act::Actor* actor);
        /// Updates the lock-on effects; called through the actor's effect list.
        virtual void update(ksys::act::Actor* actor);

        /* 0x08 */ sead::ListNode mListNode;
        /// Back-reference to this object, used by the effect list.
        /* 0x18 */ LockOnEffects* mSelf = this;
        /// The list this effect is currently linked into.
        /* 0x20 */ sead::ListImpl* mList = nullptr;
        /* 0x28 */ xlink2::HandleELink mLockOnHandle;
        /* 0x38 */ eft::Effect mCoreEffects;
        /* 0x58 */ eft::Effect mBarrierEffects;
        /* 0x78 */ xlink2::HandleELink mSignHandle;
        /* 0x88 */ f32 mScale = 1.0f;
        /* 0x8c */ bool mIsNotProtected = false;
    };

protected:
    void calc_() override;

private:
    // static_param at offset 0x20
    const f32* mHeraldTime_s{};
    // dynamic_param at offset 0x28
    bool* mWillBeProtected_d{};
    /* 0x30 */ f32 mHeraldTimer{};
    /* 0x38 */ xlink2::HandleELink mChargeCoreELink;
    /* 0x48 */ LockOnEffects mLockOnEffects;
    /* 0xd8 */ bool mIsPlayedDemo721_0{};
    /* 0xe0 */ ksys::evt::ResidentEvent mEvent;
};
KSYS_CHECK_SIZE_NX150(RemainElectricCannonBeamHerald, 0x2b0);

}  // namespace uking::action
