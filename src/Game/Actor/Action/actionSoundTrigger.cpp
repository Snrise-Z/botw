#include "Game/Actor/Action/actionSoundTrigger.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2Locator.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2UserInstanceSLink.h"

namespace uking::action {

SoundTrigger::SoundTrigger(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SoundTrigger::~SoundTrigger() = default;

bool SoundTrigger::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SoundTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    getDynamicParam_2(&mSoundDelay_d, "SoundDelay");
    getDynamicParam(&mSound_d, "Sound");
    getDynamicParam(&mSLinkInst_d, "SLinkInst");

    mSoundDelay = *mSoundDelay_d;
    if (mSoundDelay <= 0) {
        if (!emitSound())
            setFailed();
        mSoundDelay = -1;
    }

    mIsPlaying = false;
}

void SoundTrigger::leave_() {
    ksys::act::ai::Action::leave_();
}

void SoundTrigger::loadParams_() {}

bool SoundTrigger::emitSound() {
    mHandle.reset();

    // Prefer the sound user of the event that is currently playing.
    if (auto* event = ksys::evt::Manager::instance()->getActiveEvent()) {
        event->getFrameCount();
        if (auto* xlink_info = ksys::evt::Manager::instance()->getActiveEventXlinkInfo()) {
            auto* effects = xlink_info->getXLink();
            if (effects != nullptr && effects->mSLinkUserInstance != nullptr) {
                auto* user = static_cast<xlink2::UserInstanceSLink*>(effects->mSLinkUserInstance);
                xlink2::Locator locator;
                if (user->searchAsset(&locator, mSound_d.cstr())) {
                    user->emit(locator, &mHandle);
                    return true;
                }
            }
        }
    }

    // Otherwise fall back to the actor's own sound user.
    if (auto* actor = getActor()) {
        auto* actor_effects = actor->getXLink();
        if (actor_effects != nullptr && actor_effects->mSLinkUserInstance != nullptr) {
            auto* user = static_cast<xlink2::UserInstanceSLink*>(actor_effects->mSLinkUserInstance);
            xlink2::Locator locator;
            if (user->searchAsset(&locator, mSound_d.cstr())) {
                user->emit(locator, &mHandle);
                return true;
            }
        }
    }

    // Finally fall back to the global sound user.
    auto* sound_mgr = ksys::snd::SoundMgr::instance();
    if (sound_mgr->mSLinkUserInstance != nullptr) {
        auto* user = sound_mgr->mSLinkUserInstance;
        xlink2::Locator locator;
        if (user->searchAsset(&locator, mSound_d.cstr())) {
            user->emit(locator, &mHandle);
            return true;
        }
    }

    ksys::ui::playSound("Dummy_SoundTrigger", nullptr);
    return false;
}

void SoundTrigger::calc_() {
    if (mSound_d.isEmpty())
        return;

    if (mSoundDelay == 0) {
        if (!emitSound())
            setFailed();
    } else if (mSoundDelay < 0) {
        if (!isFinished() && !isFailed()) {
            xlink2::Event* event = mHandle.getEvent();
            if (event != nullptr &&
                event->getCreateId() == static_cast<u32>(mHandle.getCreateId())) {
                const bool was_playing = mIsPlaying;
                const s32 alive = event->getAliveAssetNum();
                if (!was_playing) {
                    if (alive != 0)
                        mIsPlaying = true;
                } else if (alive == 0) {
                    setFinished();
                }
            } else {
                setFinished();
            }
        }
    }

    --mSoundDelay;
}

}  // namespace uking::action
