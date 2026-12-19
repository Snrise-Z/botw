#include "Game/Actor/Action/actionFadeInOutWithOptions.h"

#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

FadeInOutWithOptions::FadeInOutWithOptions(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FadeInOutWithOptions::~FadeInOutWithOptions() = default;

bool FadeInOutWithOptions::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the fade start and finish frame values are held in different floating-point
// registers, which changes the order of the subtract and of the store of mFinishFrame; the values
// that are loaded, computed and stored are identical.
void FadeInOutWithOptions::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 start_frame = *mFadeStartFrame_s;
    mStartFrame = start_frame;

    f32 finish_frame = *mFadeFinishFrame_s;
    if (finish_frame < start_frame)
        finish_frame = start_frame + 1.0f;
    mFinishFrame = finish_frame;
    mFadeRate = 1.0f / (finish_frame - start_frame);
    mElapsedFrame = 0.0f;
    mState = start_frame == 0.0f ? 2 : 1;

    if (*mFadeType_s == 0) {
        auto* model = getActor()->getModel();
        if (!model) {
            setFailed();
            return;
        }

        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        model->setEnableRenderToDepthShadow(true, -1);

        if (*mToggleCollision_s) {
            auto* body = getActor()->getRigidBodyByName(ksys::act::getStr_Body().cstr());
            auto* cc = getActor()->getCharacterController();
            if (body && cc) {
                body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
                body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
                body->disableContactLayer(ksys::phys::ContactLayer::EntityObject);
                body->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
                cc->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
                cc->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                cc->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
                cc->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
                cc->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
                uking::act::addTgtRigidBodiesToWorld(getActor());
            }
        }

        if (*mToggleEffects_s) {
            getActor()->getXLink()->toggle(1);
            getActor()->getXLink()->mFlags |=
                u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
        }
    }

    if (*mToggleHorseOptions_s) {
        if (auto* rideable = getActor()->getRideable())
            rideable->getProcLink().mRideState = 0x200;
        if (auto* chemical = getActor()->getChemicalStuff())
            chemical->reset();
    }
}

void FadeInOutWithOptions::leave_() {
    if (*mFadeType_s != 0)
        return;

    if (!*mToggleHorseOptions_s)
        return;

    if (auto* rideable = getActor()->getRideable())
        rideable->getProcLink().mRideState &= ~0x200u;
}

void FadeInOutWithOptions::loadParams_() {
    getStaticParam(&mFadeType_s, "FadeType");
    getStaticParam(&mFadeStartFrame_s, "FadeStartFrame");
    getStaticParam(&mFadeFinishFrame_s, "FadeFinishFrame");
    getStaticParam(&mToggleAttention_s, "ToggleAttention");
    getStaticParam(&mToggleAwareness_s, "ToggleAwareness");
    getStaticParam(&mToggleEffects_s, "ToggleEffects");
    getStaticParam(&mToggleCollision_s, "ToggleCollision");
    getStaticParam(&mToggleHorseOptions_s, "ToggleHorseOptions");
}

void FadeInOutWithOptions::calc_() {
    if (*mToggleHorseOptions_s) {
        if (auto* horse = sead::DynamicCast<uking::act::HorseBase>(getActor()))
            horse->mFlags |= 0x20;
    }

    if (isFinished() || isFailed())
        return;

    auto* model = getActor()->getModel();
    if (!model) {
        setFailed();
        return;
    }

    switch (mState) {
    case 1:
        if (mElapsedFrame >= mStartFrame)
            mState = 2;
        break;
    case 2: {
        const f32 progress = mElapsedFrame * mFadeRate;
        const f32 opacity = *mFadeType_s == 0 ? progress : 1.0f - progress;
        mOpacity = sead::Mathf::clamp(opacity, 0.0f, 1.0f);
        getActor()->setModelOpacity(mOpacity);
        ksys::gfx::UkingModelRenderOptionsMgr::instance()->setShadowAlpha(model, mOpacity);
        if (mElapsedFrame >= mFinishFrame)
            mState = 3;
        break;
    }
    case 3:
        if (*mFadeType_s == 0) {
            if (*mToggleAttention_s)
                ksys::act::enableAllAttClients(getActor());
            if (*mToggleAwareness_s)
                getActor()->getAwareness()->enable();
        } else {
            getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            model->setEnableRenderToDepthShadow(false, -1);
            if (*mToggleAttention_s)
                ksys::act::disableAllAttClients(getActor());
            if (*mToggleAwareness_s)
                getActor()->getAwareness()->disable();
            if (*mToggleEffects_s)
                getActor()->getXLink()->sleep(1);
            if (*mToggleCollision_s) {
                auto* body = getActor()->getRigidBodyByName(ksys::act::getStr_Body().cstr());
                auto* cc = getActor()->getCharacterController();
                if (body && cc) {
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
                    body->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
                    cc->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
                    cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                    cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
                    cc->disableContactLayer(ksys::phys::ContactLayer::EntityObject);
                    cc->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
                    uking::act::removeTgtRigidBodiesFromWorld(getActor());
                }
            }
        }
        setFinished();
        break;
    default:
        break;
    }

    mElapsedFrame += 1.0f;
}

}  // namespace uking::action
