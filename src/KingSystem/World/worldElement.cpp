#include "KingSystem/World/worldElement.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/World/worldManager.h"
#include "aal/Handle.h"
#include "aal/Shape.h"
#include "aal/SoundSource.h"
#include "aal/SpatialCalculator.h"

namespace ksys::world {

// NON_MATCHING: the original passes the (not yet constructed) stack ElementName local as Element's
// unused first constructor argument; here the init argument is passed instead, so clang uses a
// slightly smaller stack frame and a different callee-saved register. Every field is initialized
// identically and the element name is built the same way.
ElementSpark::ElementSpark(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, false) {
    mActor = arg.mActor;
    mPosition = arg.mPosition;
    mParams = arg.mParams;

    chm::ElementName name;
    name.mName = "spark";
    if (mActor != nullptr && mActor->getChemical() != nullptr)
        name.mType = mActor->getChemical()->mElementType;

    Element::emitWrap(name, Manager::instance()->getElementHolderMaybe());
    mActor = nullptr;
}

ElementSpark::~ElementSpark() {
    if (mRigidBody != nullptr) {
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    mEffect.fadeXLink();
}

ElementUpdraft::~ElementUpdraft() {
    _68 = false;
    _69 = false;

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
        auto* event = static_cast<xlink2::EventSLink*>(mSLink.getEvent());
        if (event != nullptr && event->getCreateId() == u32(mSLink.getCreateId())) {
            auto* executor = event->getAliveAssetExecutor();
            if (executor != nullptr) {
                // xlink2::Handle shares aal::Handle's layout; the game's HandleSLink derives from
                // aal::Handle, but the trimmed xlink2 header models it as xlink2::Handle.
                auto* handle = executor->getHandle();
                auto* sound_source = reinterpret_cast<aal::Handle*>(handle)->getSoundSource();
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

    if (mShape != nullptr) {
        mShape->destroy();
        mShape = nullptr;
    }
}

ElementWindBox::~ElementWindBox() = default;

FirePillar::FirePillar() {}

FirePillar::~FirePillar() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

Tornado::Tornado() {}

Tornado::~Tornado() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    if (mShape != nullptr) {
        mShape->destroy();
        mShape = nullptr;
    }
}

UpdraftCylinder::UpdraftCylinder() {}

UpdraftCylinder::~UpdraftCylinder() {
    if (mRigidBody != nullptr) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }
}

}  // namespace ksys::world
