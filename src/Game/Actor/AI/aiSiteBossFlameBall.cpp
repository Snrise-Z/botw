#include "Game/Actor/AI/aiSiteBossFlameBall.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>

#include "Game/Actor/AI/aiBindParam.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Sent by the actor that picks up the flame ball; carries the bind information.
static constexpr u32 cPossessMessageType = 0x08000058;

// NON_MATCHING: the only difference is the base constructor reference. GanonFlameBall's
// constructor is still an unnamed row (0x71003e996c), so our out-of-line call to its aliased C1
// entry point cannot be resolved to the original target; the emitted code is otherwise identical.
SiteBossFlameBall::SiteBossFlameBall(const InitArg& arg) : GanonFlameBall(arg) {}

SiteBossFlameBall::~SiteBossFlameBall() = default;

bool SiteBossFlameBall::init_(sead::Heap* heap) {
    return GanonFlameBall::init_(heap);
}

void SiteBossFlameBall::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonFlameBall::enter_(params);

    mIsExploded = false;
    mIsHeld = true;
    mAngle = *mCountOffset_s * static_cast<f32>(*mCount_m);
    mFireTimer = 10.0f;

    auto* main_body = mActor->getMainBody();
    auto* physics = mActor->getPhysics();
    if (main_body && physics)
        main_body->setContactLayerAndHandler(ksys::phys::ContactLayer::EntityNoHit,
                                             physics->getAssignedSystemGroupHandler(0));

    if (auto* atk_body = mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "AtkBody");
        physics && atk_body)
        atk_body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorNoHit,
                                            physics->getAssignedSystemGroupHandler(1));

    if (auto* body = mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "RigidBody_0");
        physics && body)
        body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorNoHit,
                                        physics->getAssignedSystemGroupHandler(1));
}

void SiteBossFlameBall::leave_() {
    GanonFlameBall::leave_();
}

void SiteBossFlameBall::calc_() {
    GanonFlameBall::calc_();

    if (isCurrentChild("発射") && mFireTimer > 0.0f) {
        ksys::Timer::update(&mFireTimer, -1.0f);
        if (mFireTimer <= 0.0f) {
            auto* main_body = mActor->getMainBody();
            auto* physics = mActor->getPhysics();
            if (main_body && physics) {
                main_body->setContactLayerAndHandler(ksys::phys::ContactLayer::EntityObject,
                                                     physics->getAssignedSystemGroupHandler(0));
                GanonFlameBall::setAttackBodyContactLayers(main_body);
            }

            if (auto* atk_body =
                    mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "AtkBody")) {
                atk_body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorAttackEnemy,
                                                    physics->getAssignedSystemGroupHandler(1));
                GanonFlameBall::addAttackRigidBodyToWorld(atk_body);
            }

            if (auto* body =
                    mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), "RigidBody_0");
                physics && body)
                body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorEnemy,
                                                physics->getAssignedSystemGroupHandler(1));
        }
    }

    mIsHeld = false;
}

void SiteBossFlameBall::loadParams_() {
    GanonFlameBall::loadParams_();
    getStaticParam(&mChemicalIndex_s, "ChemicalIndex");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
    getStaticParam(&mCountOffset_s, "CountOffset");
    getStaticParam(&mIsInfluence_s, "IsInfluence");
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

sead::Vector3f SiteBossFlameBall::getTransOffset() {
    return *mPosOffset_m;
}

void SiteBossFlameBall::addAttackRigidBodyToWorld(ksys::phys::RigidBody*) {}

// NON_MATCHING: the inlined quaternion/matrix arithmetic is scheduled and register-allocated
// differently (the original keeps the axis and result vectors in other registers and reserves
// 16 more bytes of stack); the three axis-angle rotations, the rotated offset and the resulting
// TransOffset dynamic parameter are identical.
void SiteBossFlameBall::calcHold() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    sead::Vector3f offset = getTransOffset();

    const f32 angle_step = sead::Mathf::pi() / 5.0f;
    const s32 count = *mCount_m;

    sead::Quatf quat;
    sead::Matrix33f rot;
    quat.setAxisRadian(sead::Vector3f::ex, static_cast<f32>(count % 5) * angle_step);
    rot.fromQuat(quat);

    sead::Vector3f axis = rot * sead::Vector3f::ey;

    quat.setAxisRadian(sead::Vector3f::ey, static_cast<f32>(count / 4) * angle_step);
    rot.fromQuat(quat);
    axis = rot * axis;

    quat.setAxisRadian(axis, mAngle);
    rot.fromQuat(quat);

    offset += rot * sead::Vector3f(*mMoveOffset_s, 0.0f, 0.0f);
    mAngle += *mMoveSpeed_s;

    child->setDynamicParam(offset, "TransOffset");
}

bool SiteBossFlameBall::isForceDeleteRequested() {
    if (mIsHeld)
        return false;

    if (auto* chemical = mActor->getChemicalObject(*mChemicalIndex_s)) {
        if (chemical->getVanishFlags() & 2)
            return true;
    }

    return mIsForceDelete;
}

bool SiteBossFlameBall::shouldExplode() {
    if (mIsExploded)
        return true;

    if (uking::act::hasSensorAttackInfo(mActor))
        mIsExploded = true;
    // The original re-tests the flag on this path (always false), keeping the same control flow.
    else if (mIsExploded)
        return true;

    return false;
}

bool SiteBossFlameBall::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check.
    asm("" : "+r"(msg));
#endif
    if (msg == nullptr || msg->getBrokerId() != u32(-1))
        return GanonFlameBall::handleMessage_(*msg);

    if (msg->getType().value != cPossessMessageType)
        return GanonFlameBall::handleMessage_(*msg);

    if (msg->getUserData() == nullptr)
        return GanonFlameBall::handleMessage_(*msg);

    auto* data = static_cast<BindParam*>(msg->getUserData());
    if (getCurrentChild() == nullptr)
        return GanonFlameBall::handleMessage_(*msg);

    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(const_cast<char*>(data->mNodeName.cstr()), "NodeName",
                    ksys::AIDefParamType::String, -1);
    pack.addVec3(getRotOffset(), "RotOffset", -1);
    pack.addVec3(getTransOffset(), "TransOffset", -1);
    pack.addBool(true, "IsKeepParentActor", -1);
    pack.acquireActor(nullptr, "ParentActor", -1);
    changeChild("所持", &pack);
    return true;
}

s32 SiteBossFlameBall::getAtAttr() {
    return *mAtAttr_s;
}

}  // namespace uking::ai
