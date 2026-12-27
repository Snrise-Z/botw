#include "KingSystem/World/worldElementDirectionalWindOrGust.h"

#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"
#include "KingSystem/World/worldManager.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"
#include "aal/SpeakerBalanceUnifier.h"

namespace ksys::world {

ElementDirectionalWindOrGust* ElementDirectionalWindOrGust::create(const InitArg& arg) {
    auto* mgr = Manager::instance();
    auto* world = mgr->getChemicalMgr()->mChemicalWorld;
    if (world == nullptr)
        return nullptr;
    return createElementDirectionalWindOrGust(world, arg);
}

// NON_MATCHING: the original passes a reference to the (not yet constructed) stack ElementName
// local as Element's unused first constructor argument; here the init argument is passed instead,
// as in ElementWater/ElementSpark. clang also schedules the Params and handle initialisation in a
// different order. Every field is initialised identically and the element name is built the same
// way.
ElementDirectionalWindOrGust::ElementDirectionalWindOrGust(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, false) {
    mRigidBody = nullptr;
    mShouldEmitELink = false;
    mELink.reset();
    mSLink.reset();
    mShouldEmitSLink = false;
    mShape = nullptr;
    mUseShapeForSound = false;
    mActor = nullptr;
    mPosition = sead::Vector3f::zero;
    mDirection = sead::Vector3f::ex;

    mParams = arg.mParams;

    mActor = arg.mActor;
    mPosition = arg.mPosition;
    mDirection = arg.mDirection;

    const f32 length = sead::Mathf::sqrt(mDirection.x * mDirection.x + mDirection.y * mDirection.y +
                                         mDirection.z * mDirection.z);
    if (length > 0.0f)
        mDirection *= 1.0f / length;

    chm::ElementName name;
    name.mName = (mParams.mFlags & 2) != 0 ? "gust" : "directional_wind";
    if (mActor != nullptr && mActor->getChemical() != nullptr)
        name.mType = mActor->getChemical()->mElementType;

    Element::emitWrap(name, Manager::instance()->getElementHolderMaybe());

    if ((mParams.mFlags & 4) != 0)
        mUseShapeForSound = true;

    mActor = nullptr;
}

ElementDirectionalWindOrGust::~ElementDirectionalWindOrGust() {
    if (mRigidBody != nullptr) {
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    mShouldEmitELink = false;

    {
        auto* event = mELink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mELink.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                mELink.getEvent(), "HandleELink::fade(%s)",
                xlink2::solveOffset<char>(mELink.getEvent()->getAssetCallTable()->keyNamePos));
            mELink.getEvent()->fade(-1);
            mELink.reset();
        }
    }

    {
        auto* event = mSLink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mSLink.getCreateId())) {
            auto* executor = static_cast<xlink2::EventSLink*>(event)->getAliveAssetExecutor();
            if (executor != nullptr) {
                auto* sound_source = executor->getHandle()->getSoundSource();
                if (sound_source != nullptr) {
                    auto* calculator = sound_source->getSpatialCalculator();
                    if (calculator != nullptr)
                        calculator->detachShape(true);
                }
            }
        }
    }

    {
        auto* event = mSLink.getEvent();
        if (event != nullptr && event->getCreateId() == u32(mSLink.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(
                mSLink.getEvent(), "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(mSLink.getEvent()->getAssetCallTable()->keyNamePos));
            mSLink.getEvent()->fade(-1);
        }
    }

    mShouldEmitSLink = false;

    if (mShape != nullptr) {
        mShape->destroy();
        mShape = nullptr;
    }
}

void ElementDirectionalWindOrGust::updateSLink() {
    if (mParams.mFlags & (1 << 5))
        return;
    if (!snd::env::getChannelEvent(mSLink) && mShouldEmitSLink)
        doEmitSLink();

    auto* event = snd::env::getChannelEvent(mSLink);
    if (!event)
        return;
    if (mUseShapeForSound) {
        if (mShape) {
            const auto origin = mShape->mMatrix.getTranslation();
            const auto axis = mPosition - origin;
            mShape->setVector(axis);
        }
    } else {
        event->setPos(mPosition);
    }

    event = snd::env::getChannelEvent(mSLink);
    if (!event)
        return;
    auto* executor = event->getAliveAssetExecutor();
    if (!executor)
        return;
    auto* source = executor->getHandle()->getSoundSource();
    if (!source)
        return;
    auto* unified = source->getUnifiedSoundHandle().getSoundSource();
    if (!unified)
        return;

    if (unified->getState() <= aal::SoundSource::State::Playing)
        unified->setReleaseTime(2.0f);
    if (auto* supplier = unified->getSpeakerBalanceSupplier()) {
        if (auto* unifier = sead::DynamicCast<aal::SpeakerBalanceUnifier>(supplier))
            unifier->setSpeakerBalanceMoveStep(0.25f);
    }
}

bool ElementDirectionalWindOrGust::isDynamicElement() {
    return true;
}

bool ElementDirectionalWindOrGust::hasWindInfluence() {
    return true;
}

u32 ElementDirectionalWindOrGust::getPowerLevel() {
    return u32((mParams.mFlags >> 6) & 1) + 1;
}

}  // namespace ksys::world
