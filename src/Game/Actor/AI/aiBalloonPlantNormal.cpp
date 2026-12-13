#include "Game/Actor/AI/aiBalloonPlantNormal.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::ai {

// The tag an actor must have for the balloon plant to attach to it.
// TODO: the tag's name is still unknown; only its hash is.
constexpr u32 cAttachTargetTag = 0x94dcb517;

BalloonPlantNormal::BalloonPlantNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BalloonPlantNormal::~BalloonPlantNormal() = default;

bool BalloonPlantNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the zero-vector reset is copied component by component instead of with the wider
// stores the original uses; register allocation also differs. The instructions are otherwise
// identical.
void BalloonPlantNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    createRopeActor();

    mConnectRigidName_d.copy("Body");

    ksys::act::disableAllAttClients(getActor());

    mAttached = false;
    mConnectRigidOffset = sead::Vector3f::zero;
    mConnectRigidName_d.clear();
    mAttachTargetId = 0;

    changeChild("準備待機");
}

// NON_MATCHING: adding sead::Vector3f::zero reloads the zero vector from memory instead of using
// the immediate zero the original uses. The instructions are otherwise identical.
void BalloonPlantNormal::createRopeActor() {
    if (mRopeActorHandle.isAllocatedOrFailed())
        mRopeActorHandle.deleteProc();

    ksys::act::InstParamPack params;
    params->addPosition(getActor()->getMtx().getTranslation() + sead::Vector3f::zero);
    params->addScale(sead::Vector3f(1.0f, *mRopeLength_s, 1.0f));

    ksys::act::ActorCreator::instance()->requestCreateActor(
        mRopeActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mRopeActorHandle, &params, nullptr, 2);
}

// NON_MATCHING: the zero-vector reset is copied component by component instead of with the wider
// stores the original uses, and the compiler lays some basic blocks out differently. The
// instructions are otherwise identical.
void BalloonPlantNormal::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("準備待機")) {
            mAttached = false;
            mConnectRigidOffset = sead::Vector3f::zero;
            mConnectRigidName_d.clear();
            mAttachTargetId = 0;
            getActor()->resetConnectedCalcChild(false);
            changeChild("失敗");
        } else {
            setFinished();
        }
        return;
    }

    if (!isCurrentChild("準備待機"))
        return;
    if (!mRopeActorHandle.isProcReady())
        return;

    if (mAttached) {
        if (checkAttachTarget()) {
            changeToParasitizeChild();
            mAttached = false;
            mConnectRigidOffset = sead::Vector3f::zero;
            mConnectRigidName_d.clear();
            mAttachTargetId = 0;
            return;
        }

        mAttached = false;
        mConnectRigidOffset = sead::Vector3f::zero;
        mConnectRigidName_d.clear();
        mAttachTargetId = 0;
    }

    findAttachTargetBelow();
}

// NON_MATCHING: the boolean result is materialised with a conditional-set instead of a branch to
// a constant. The instructions are otherwise identical.
[[gnu::noinline]] bool BalloonPlantNormal::checkAttachTarget() {
    auto* child = sead::DynamicCast<ksys::act::Actor>(getActor()->getConnectedCalcChild());
    if (!child)
        return false;
    if (mAttachTargetId != child->getId())
        return false;
    if (child->findPhysicsBodyByName("Body", mConnectRigidName_d.cstr()))
        return true;
    return false;
}

// NON_MATCHING: the temporary safe string used for the parameter name is materialised after the
// string termination check rather than before it. Scheduling only; the instructions are otherwise
// identical.
void BalloonPlantNormal::changeToParasitizeChild() {
    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mRopeActorHandle, "RopeActorHandle", ksys::AIDefParamType::BaseProcHandle,
                      -1);
    params.addPointer(mConnectRigidName_d.getBuffer(), "ConnectRigidName",
                      ksys::AIDefParamType::String, -1);
    params.addVec3(mConnectRigidOffset, "ConnectRigidOffset", -1);
    changeChild("寄生する", &params);
}

// NON_MATCHING: register allocation and basic-block layout differ (the compiler merges or exits
// some string-length scan blocks differently). The instructions and control flow are otherwise
// identical.
void BalloonPlantNormal::findAttachTargetBelow() {
    if (mAttached)
        return;

    auto* actor = getActor();
    auto* group_handler =
        uking::act::getActorPhysicsSystemGroupHandler(actor, ksys::phys::ContactLayerType::Entity);

    ksys::phys::SphereCast cast(ksys::phys::ContactLayer::EntitySmallObject,
                                ksys::phys::GroundHit::HitAll, group_handler, 8,
                                ksys::phys::ShapeCast::Mode::ClosestHit, sead::Vector3f::zero, 0.5f,
                                sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

    if (auto* info = cast.getContactPointInfo()) {
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityTree);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntitySmallObject);

        cast.setStartAndDisplacementScaled(actor->getMtx().getTranslation(), -sead::Vector3f::ey,
                                           0.1f);

        if (cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
            auto it = info->begin();
            const auto end = info->end();
            while (it != end) {
                sead::Vector3f contact_pos;
                it.getPointPosition(&contact_pos,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

                auto* body = it.getPoint()->body_b;
                if (body && body->getMotionType() == ksys::phys::MotionType::Dynamic) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    if (auto* tag =
                            sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag()))
                        tag->acquireActor(&accessor);

                    if (accessor.hasProc() && !accessor.hasConnectedCalcParent() &&
                        accessor.hasTag(cAttachTargetTag)) {
                        mConnectRigidName_d.copy(body->getHkBodyName());

                        if (!mConnectRigidName_d.isEmpty()) {
                            mAttachTargetId = accessor.getId();

                            sead::Matrix34f mtx;
                            body->getTransform(&mtx);
                            sead::Matrix34CalcCommon<float>::inverse(mtx, mtx);
                            mConnectRigidOffset = mtx * contact_pos;

                            accessor.setThisActorAsChild(actor, false);
                            mAttached = true;
                            break;
                        }
                    }
                }

                do {
                    ++it;
                } while (it != end &&
                         it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
            }
        }
    }
}

void BalloonPlantNormal::leave_() {
    if (mRopeActorHandle.hasProcCreationFailed())
        mRopeActorHandle.deleteProcIfFailed();

    if (mRopeActorHandle.isAllocatedOrFailed())
        mRopeActorHandle.deleteProc();
}

void BalloonPlantNormal::loadParams_() {
    getStaticParam(&mRopeLength_s, "RopeLength");
    getStaticParam(&mRopeActorName_s, "RopeActorName");
}

}  // namespace uking::ai
