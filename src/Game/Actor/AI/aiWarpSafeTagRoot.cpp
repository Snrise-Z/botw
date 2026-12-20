#include "Game/Actor/AI/aiWarpSafeTagRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actIPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Sound/sndBgm.h"
#include "KingSystem/System/GameConfig.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// NON_MATCHING: codegen only. The xlink handles in the fog effect type have a non-trivial
// default constructor in the modelled xlink2 library, so zeroing the effect is emitted as four
// stores that leave the struct's padding untouched instead of two 16-byte stores that include it.
WarpSafeTagRoot::WarpSafeTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mMistLevel.value = 0.0f;
    mMistLevel.prev_value = 0.0f;
    mHasSetEnvMistFlag = false;
    mIsMistActive = false;
    mFogEffectState = 0;
}

WarpSafeTagRoot::~WarpSafeTagRoot() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the destructor from being folded into the base class's, which would drop the store
    // of this class's vtable pointer.
    asm("");
#endif
}

bool WarpSafeTagRoot::init_(sead::Heap* heap) {
    mIsMistActive = false;
    return true;
}

void WarpSafeTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mMistLevel.value = 0.0f;
    mMistLevel.prev_value = 0.0f;
    mIsMistActive = false;
    mFogEffectState = 0;
    mHasSetEnvMistFlag = false;
    mActor->refreshState();
}

void WarpSafeTagRoot::leave_() {
    mFogEffect.fadeXLink();
}

// The warp mist is suppressed while the player is drowning (swimming with no stamina left).
// NON_MATCHING: codegen only. At the `mFogEffectState = 0` site the compiler merges the two
// adjacent zero stores of mMistLevel.value and mMistLevel.prev_value into one 8-byte store,
// which makes the function 4 bytes shorter and frees a callee-saved register: the drowning flag
// and the values that stay live across the effect state machine are assigned to different
// registers, so the prologue and the epilogue save and restore one register less. The executed
// logic is identical.
void WarpSafeTagRoot::calc_() {
    mActor->refreshState();

    bool is_drowning = false;
    auto* player = uking::act::PlayerInfo::instance()->getPlayer();
    if (player && player->isSwimming() && player->getStaminaTiredState(-1.0f) == 2) {
        is_drowning = true;
    } else if (mIsMistActive) {
        mMistLevel.chase(1.0f, 0.011f);
        mActor->emitBasicSigOn();
        ksys::world::Manager::instance()->getEnvMgr()->mEventWindAEnded = true;
    } else {
        mActor->emitBasicSigOff();

        if (mActor->checkBasicSig() &&
            (!ksys::world::Manager::instance()->getEnvMgr()->mEventWindActive ||
             mHasSetEnvMistFlag)) {
            mHasSetEnvMistFlag = true;
            ksys::world::Manager::instance()->getEnvMgr()->mEventWindActive = true;

            // Ramp the mist level up to at least the strength the environment asks for.
            const f32 intensity =
                ksys::world::Manager::instance()->getEnvMgr()->getWarpMistIntensity();
            if (mMistLevel.value < intensity)
                mMistLevel.chase(intensity, 1.0f);
            mMistLevel.chase(1.0f, 0.011f);

            if (mMistLevel.value >= 1.0f &&
                !ksys::world::Manager::instance()->getEnvMgr()->mEventWindAEnded &&
                !ksys::world::Manager::instance()->getEnvMgr()->mEventWindBEnded)
                mIsMistActive = true;
        } else {
            if (mMistLevel.value <= 0.0f && mHasSetEnvMistFlag) {
                ksys::world::Manager::instance()->getEnvMgr()->mEventWindActive = false;
                mHasSetEnvMistFlag = false;
            }
            mMistLevel.chase(0.0f, 0.02f);
        }
    }

    mMistLevel.updateStats();

    if (!ksys::GameConfig::getInstance()->mEnableWarpMist) {
        auto* player_link = ksys::act::ActorSystem::instance()->getPlayerIPlayer();

        switch (mFogEffectState) {
        case 0:
            if (mActor->checkBasicSig() && !is_drowning) {
                if (player_link) {
                    ksys::xlink::xlinkSearchAndEmit(player_link->getPlayer(), "MayoiReturnFog",
                                                    ksys::xlink::SearchType::Both, &mFogEffect);
                    if (ksys::snd::getMazeForestBgmMaybe())
                        ksys::snd::fadeBgm(ksys::snd::getMazeForestBgmMaybe(), true);
                }
                ++mFogEffectState;
            }
            break;

        case 1:
            if (!mActor->checkBasicSig() || is_drowning) {
                mFogEffectState = 0;
                mMistLevel.value = 0.0f;
                mMistLevel.prev_value = 0.0f;

                if (mIsMistActive) {
                    ksys::xlink::killActorXLinks(player_link->getPlayer(),
                                                 ksys::xlink::SearchType::Both);
                    mIsMistActive = false;
                } else {
                    mFogEffect.fadeXLink();
                    if (ksys::snd::getMazeForestBgmMaybe())
                        ksys::snd::fadeBgm(ksys::snd::getMazeForestBgmMaybe(), false);
                }
            }
            break;
        }
    }

    if (mFogEffectState != 0 && !ksys::world::Manager::instance()->getEnvMgr()->mEventWindBEnded &&
        mHasSetEnvMistFlag)
        ksys::world::Manager::instance()->getEnvMgr()->setWarpMistIntensity(
            sead::Mathf::clampMax(mMistLevel.value, 1.0f));
}

void WarpSafeTagRoot::loadParams_() {}

}  // namespace uking::ai
