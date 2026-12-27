#include "KingSystem/World/worldElementWater.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Resource.h>
#include <xlink2/xlink2Util.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

namespace {

// Unidentified flag at 0x710262012c; when set, water elements enable an extra behaviour flag.
bool sWaterElementExtraFlag = false;

void fadeHandle(xlink2::HandleELink& handle) {
    auto* event = handle.getEvent();
    if (event == nullptr || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleELink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), "HandleELink::fade(%s)",
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(-1);
}

}  // namespace

ElementWater* ElementWater::create(const InitArg& arg) {
    auto* mgr = Manager::instance();
    auto* world = mgr->getChemicalMgr()->mChemicalWorld;
    if (!world)
        return nullptr;
    return createElementWater(world, arg);
}

// NON_MATCHING: the original passes a reference to the stack element name local (which it only
// constructs later) as Element's constructor's unused first argument; here that argument is the
// init argument instead. clang also schedules the parameter copy and the vector normalization
// differently. Every field is initialized identically.
ElementWater::ElementWater(const InitArg& arg, sead::Heap* heap)
    : Element(reinterpret_cast<const chm::ElementName&>(arg), heap, false) {
    _88 = arg.mActor;

    mPosition = arg.mPosition;
    mDirection = arg.mDirection;
    const f32 length = sead::Mathf::sqrt(mDirection.x * mDirection.x + mDirection.y * mDirection.y +
                                         mDirection.z * mDirection.z);
    if (length > 0.0f)
        mDirection *= 1.0f / length;

    mParams = arg.mParams;
    _88 = nullptr;

    if (sWaterElementExtraFlag)
        mParams.mFlags |= 2;

    mRadius = arg.mParams.mRadius;

    chm::ElementName name;
    name.mName = "water";
    if (arg.mActor != nullptr && arg.mActor->getChemical() != nullptr)
        name.mType = arg.mActor->getChemical()->mElementType;

    Element::emitWrap(name, Manager::instance()->getElementHolderMaybe());
}

ElementWater::~ElementWater() {
    if (mSensorBody) {
        mSensorBody->resetLinkedRigidBody();
        delete mSensorBody;
        mSensorBody = nullptr;
    }

    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    if (mContactPointInfo) {
        phys::ContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }

    if (!(mParams.mFlags & 2)) {
        fadeHandle(mELink);
        fadeHandle(mSubELink);
    }
}

}  // namespace ksys::world
