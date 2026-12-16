#include "Game/Actor/Action/actionMoonMove.h"

#include <math/seadMatrix.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include <xlink2/xlink2Resource.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/World/worldEnvMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldSkyMgr.h"
#include "KingSystem/World/worldTimeMgr.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

/// xlink2::EventELink::mDelayEmitParam is private and directly follows the Event base, so
/// compute its address instead of accessing the member directly.
xlink2::EventELink::DelayEmitParam* getDelayEmitParam(xlink2::Event* event) {
    return reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(reinterpret_cast<u8*>(event) +
                                                                 sizeof(xlink2::Event));
}

}  // namespace

MoonMove::MoonMove(const InitArg& arg)
    : ksys::act::ai::Action(arg), mIsBloodyMoonEffectActive(false), mEffect() {}

MoonMove::~MoonMove() = default;

bool MoonMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoonMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* as_list = getActor()->getASList()) {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
        as_list->x_3(0, 0, &ksys::as::Sequence::setFrame, 0.0f);
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Change", 1, 0, true);
        as_list->x_3(1, 0, &ksys::as::Sequence::setFrame, 0.0f);
    }

    ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(getActor()->getModel());
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(getActor()->getModel(), false);
}

void MoonMove::leave_() {
    auto* event = mEffect.mELink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mEffect.mELink.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleELink::kill(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mEffect.mELink.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mEffect.mELink.getEvent(), "HandleELink::kill(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mEffect.mELink.getEvent()->kill();
    }

    event = mEffect.mSLink.getEvent();
    if (event != nullptr && event->getCreateId() == u32(mEffect.mSLink.getCreateId())) {
        auto* user_instance = event->getUserInstance();
        auto* asset_call_table = event->getAssetCallTable();
        user_instance->checkAndErrorCallInCalc(
            "HandleSLink::fade(%s)", xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        asset_call_table = mEffect.mSLink.getEvent()->getAssetCallTable();
        user_instance->printLogFadeOrKill(mEffect.mSLink.getEvent(), "HandleSLink::fade(%s)",
                                          xlink2::solveOffset<char>(asset_call_table->keyNamePos));

        mEffect.mSLink.getEvent()->fade(-1);
    }
}

void MoonMove::loadParams_() {}

// NON_MATCHING: the moon scale that is written to the actor at the end of the function is
// carried across the animation call in a general-purpose register in the original instead of a
// floating-point one, which also makes the prologue and epilogue save a different callee-saved
// register; the three independent moves around the animation call and the two flag operations
// that set the actor's "deleted" flag are scheduled in a different order. The computed values,
// the calls made and the control flow are identical.
void MoonMove::calc_() {
    const f32 moon_scale = ksys::world::Manager::instance()->getSkyMgr()->getMoonScale();
    const f32 time = ksys::world::Manager::instance()->getTimeMgr()->getTimeForSkyEnv();

    sead::Matrix34f mtx;
    mtx.makeRT(sead::Vector3f(0.785f, 0.0f, 0.0f),
               ksys::world::Manager::instance()->getSkyMgr()->getMoonActorPos());
    getActor()->setMtxAndFlag(mtx);

    auto& flags2 = getActor()->getActorFlags2();
    flags2.change(ksys::act::Actor::ActorFlag2::IsDeleted, time >= 60.0f && time <= 315.0f);
    if (ksys::world::Manager::instance()->getStageType() == ksys::StageType::Indoor)
        getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsDeleted);

    getActor()->getASList()->x_3(
        0, 0, &ksys::as::Sequence::setFrame,
        static_cast<f32>(ksys::world::Manager::instance()->getTimeMgr()->getMoonType()));

    f32 scale = moon_scale;
    f32 blood_moon_value = 0.0f;
    if (ksys::world::Manager::instance()->isMainField() &&
        ksys::world::Manager::instance()->getStageType() == ksys::StageType::OpenWorld) {
        const bool is_bloody_moon_night =
            time >= 315.0f && ksys::world::Manager::instance()->getEnvMgr()->isBloodMoonNight();
        const bool is_bloody_day =
            ksys::world::Manager::instance()->getTimeMgr()->wasBloodyDay() && time < 15.0f;
        if (is_bloody_moon_night || is_bloody_day) {
            // The blood moon effect tweens the moon actor's scale and its emission parameter while
            // the night is about to start (or is ending).
            f32 scale_mult = 1.0f;
            const f32 moon_time = ksys::world::Manager::instance()->getTimeMgr()->getTime();
            if (moon_time > 315.0f) {
                blood_moon_value = 900.0f;
                scale_mult = 2.0f;
            } else if (moon_time < 1.25f) {
                const f32 t = (1.25f - moon_time) / 1.25f;
                blood_moon_value = (1.0f - t) * 900.0f + 900.0f;
                scale_mult = t + 1.0f;
            }

            if (moon_time > 1.0f / 60.0f && moon_time < 15.0f &&
                ksys::world::Manager::instance()->getTimeMgr()->wasBloodyDay()) {
                if (mIsBloodyMoonEffectActive) {
                    mIsBloodyMoonEffectActive = false;
                    mEffect.fadeXLink();
                }
            } else if (!mIsBloodyMoonEffectActive) {
                mIsBloodyMoonEffectActive = true;
                ksys::xlink::xlinkSearchAndEmit(getActor(), "BloodyMoon",
                                                ksys::xlink::SearchType::Both, &mEffect);

                auto* event = mEffect.mELink.getEvent();
                if (event != nullptr && event->getCreateId() == u32(mEffect.mELink.getCreateId())) {
                    // The value the effect's emitter set is force-calculated with. xlink2's
                    // header leaves the field unnamed.
                    auto* param = getDelayEmitParam(event);
                    param->_0xdc = static_cast<s32>(blood_moon_value);
                    param->flag1.setBit(21);
                }
            }

            scale = moon_scale * scale_mult;
        } else if (mIsBloodyMoonEffectActive) {
            mIsBloodyMoonEffectActive = false;
            mEffect.fadeXLink();
        }
    }

    getActor()->getASList()->x_3(1, 0, &ksys::as::Sequence::setFrame, blood_moon_value);
    getActor()->getScale().set(scale, scale, scale);
}

}  // namespace uking::action
