#include "Game/Actor/Action/actionForkASTrgRemainsHowl.h"

#include <prim/seadBitUtil.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/IceMakerMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"
#include "xlink2/xlink2EventSLink.h"
#include "xlink2/xlink2HandleSLink.h"

namespace uking::action {

namespace {

/// Returns whether the sound link event @a handle points at is still alive.
bool isHandleValid(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle.getCreateId());
}

}  // namespace

ForkASTrgRemainsHowl::ForkASTrgRemainsHowl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgRemainsHowl::~ForkASTrgRemainsHowl() = default;

bool ForkASTrgRemainsHowl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the message type temporary is placed in a different stack slot; the operations
// and the calls are identical.
void ForkASTrgRemainsHowl::enter_(ksys::act::ai::InlineParamPack* params) {
    setBodyPlayerContactEnabled(true);

    ksys::act::ActorLinkConstDataAccess player;
    if (uking::act::PlayerInfo::getPlayerMaybe(&player))
        sendMessageMaybe(*player.getMessageTransceiverId(), ksys::MessageType(0x080000b2), nullptr);

    mFlags.set(Flag::Changeable);
    emitRoarSeAtHead();
    updateCameraWaterRemainsData();
}

void ForkASTrgRemainsHowl::leave_() {
    setBodyPlayerContactEnabled(false);
}

void ForkASTrgRemainsHowl::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mIsTargetLost_d, "IsTargetLost");
}

// NON_MATCHING: the message type temporary is placed in a different stack slot; the operations
// and the calls are identical.
void ForkASTrgRemainsHowl::calc_() {
    if (isFinished() || isFailed())
        return;

    if (uking::ai::checkASHoldEventActive(mActor, 0x2f, nullptr, *mTargetBone_s, *mSeqBank_s)) {
        ksys::act::ActorLinkConstDataAccess camera;
        uking::act::acquireCameraActor(camera);
        sendMessageMaybe(*camera.getMessageTransceiverId(), ksys::MessageType(0x08800005), nullptr);
    }

    if (!uking::ai::checkASTriggerEvent(mActor, 0x3b, nullptr, *mTargetBone_s, *mSeqBank_s))
        return;

    if (*mIsTargetLost_d) {
        setFailed();
        return;
    }

    ksys::xlink::xlinkSearchAndEmit(mActor, "Roar", ksys::xlink::SearchType::ELink, &mRoarEffect);

    // The handle is only used to start the sound, so it is dropped at the end of the block.
    if (mActor) {
        xlink2::HandleSLink handle;
        ksys::snd::emitSLink(mActor, "RoarWaveHit", &handle);
    }

    applyRoarWaveToPlayer();
}

void ForkASTrgRemainsHowl::setBodyPlayerContactEnabled(bool enabled) {
    auto* body_set = mActor->getRigidBodyByName(ksys::act::getStr_Body().cstr());
    if (!body_set)
        return;

    auto& bodies = body_set->getRigidBodies();
    const s32 num_bodies = bodies.size();
    for (s32 i = 0; i < num_bodies; ++i) {
        auto* body = bodies[i];
        if (!body)
            continue;

        // The head and the spine may still hurt the player while the roar is playing.
        if (body->getHkBodyName().findIndex(sead::SafeString("Spine")) != -1 ||
            body->getHkBodyName().findIndex(sead::SafeString("Head")) != -1)
            continue;

        if (enabled)
            body->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        else
            body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    }
}

// NON_MATCHING: the two validity tests of the bone access key are made in the opposite order and
// the model unit index is scaled with a different sequence; the values, the calls and the control
// flow are identical.
void ForkASTrgRemainsHowl::emitRoarSeAtHead() {
    auto* actor = mActor;
    if (!actor)
        return;

    xlink2::HandleSLink handle;
    ksys::snd::emitSLink(actor, "RoarSe", &handle);
    if (!isHandleValid(handle))
        return;

    auto* as_list = actor->getASList();
    if (!as_list)
        return;
    auto* model = as_list->mModel;
    if (!model)
        return;

    const gsys::BoneAccessKey key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(sead::SafeString("Head")));
    if (!key.isValid())
        return;

    sead::Matrix34f head_mtx;
    model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&head_mtx,
                                                                            key.bone_index);

    if (!isHandleValid(handle))
        return;

    static_cast<xlink2::EventSLink*>(handle.getEvent())->setPos(head_mtx.getTranslation());
}

// NON_MATCHING: the two validity tests of the bone access key are made in the opposite order, the
// model unit index is scaled with a different sequence, the actor matrix translation and the bone
// position are stored to the stack in a different order and the actor matrix address is recomputed
// for the call instead of being kept in a register; the values, the calls and the control flow are
// identical.
void ForkASTrgRemainsHowl::updateCameraWaterRemainsData() {
    ksys::act::ActorLinkConstDataAccess camera;
    uking::act::acquireCameraActor(camera);

    sead::Vector3f pos = mActor->getMtx().getTranslation();

    auto* model = mActor->getModel();
    if (model) {
        const gsys::BoneAccessKey key = sead::BitUtil::bitCast<gsys::BoneAccessKey>(
            model->searchBone(sead::SafeString("Nose_1")));
        if (key.isValid()) {
            sead::Matrix34f nose_mtx;
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&nose_mtx,
                                                                                    key.bone_index);
            pos = nose_mtx.getTranslation();
        }
    }

    uking::act::Camera::setWaterRemainsData(camera, &mActor->getMtx(), &pos);
}

// NON_MATCHING: code generation only. The choice between the two ends of the actor's X axis is
// made with conditional selects instead of branches and the player position is kept in
// floating-point registers instead of being passed between integer and floating-point registers, so
// some temporaries get their own stack slots (the frame is one vector larger) and the instruction
// scheduling around the two calls differs; the same values are computed, the same functions are
// called in the same order and the same fields are written.
void ForkASTrgRemainsHowl::applyRoarWaveToPlayer() {
    ksys::act::ActorLinkConstDataAccess player;
    if (!uking::act::PlayerInfo::getPlayerMaybe(&player))
        return;

    auto* actor = mActor;
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const sead::Vector3f player_pos = player.getActorMtx().getTranslation();

    if (mRoarEffect.isValid()) {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        mtx.setTranslation(player_pos);
        mRoarEffect.setMtx(mtx);
    }

    // The roar pushes the player directly away from the actor. When the player is right above or
    // below the actor, the actor's own X axis is used instead.
    sead::Vector3f dir = player_pos - actor_pos;
    const f32 dist = dir.length();

    // The knockback gets weaker the further away the player is from the actor.
    const f32 rate =
        sead::Mathf::clamp(sead::Mathf::clamp(100.0f - dist, 1.0f, 100.0f) / 10.0f, 1.0f, 2.5f);

    if (sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z) <= 0.0f)
        dir = actor->getMtx() * sead::Vector3f(1.0f, 1.0f, 0.0f);
    dir.normalize();

    // The wave follows the end of the actor's X axis that is closer to the player.
    const sead::Matrix34f& mtx = actor->getMtx();
    sead::Vector3f axis_dir = sead::Vector3f::ex;
    const sead::Vector3f axis_pos_a = mtx * axis_dir;
    axis_dir.negate();
    const sead::Vector3f axis_pos_b = mtx * axis_dir;

    if ((player_pos - axis_pos_a).squaredLength() < (player_pos - axis_pos_b).squaredLength())
        axis_dir = sead::Vector3f::ex;

    sead::Vector3f axis;
    axis.setRotated(mtx, axis_dir);

    ksys::util::slerpVec3(&dir, &axis, 0.4f);
    dir.normalize();

    uking::act::Struct20_2 info;
    info.mField_8 = 0;
    info.mField_14 = 14;
    info.mField_18 = 24;
    info.mField_20 = dir;
    info.mField_2C = rate;
    info.mField_30 = true;
    player.combineDamageInfo(&info);

    if (auto* ice_maker = IceMakerMgr::instance())
        ice_maker->requestRemoveAllIceBlocks();
}

}  // namespace uking::action
