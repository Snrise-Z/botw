#include "Game/Actor/Action/actionNPCTebaApproachPlayer.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {

// AttentionBinder::receive() returns an int whose bit 0 reports whether the message was handled;
// the original treats the result as the boolean it returns from handleMessage_(). Routing the call
// through this indirection keeps the int-to-bool conversion out of handleMessage_() itself, whose
// call to receive() is a tail call in the original binary.
__attribute__((noinline)) bool receiveAttentionMessage(uking::act::AttentionBinder& binder,
                                                       const ksys::Message& message) {
    return binder.uking::act::AttentionBinder::receive(message) & 1;
}

}  // namespace

// NON_MATCHING: the compiler schedules the zero-initialisation stores of the six static-param
// pointer members in a different order; the same stores are emitted.
NPCTebaApproachPlayer::NPCTebaApproachPlayer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCTebaApproachPlayer::~NPCTebaApproachPlayer() = default;

NPCTebaApproachPlayer::AttentionBinder::~AttentionBinder() = default;

bool NPCTebaApproachPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCTebaApproachPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    cc->setMotionType(ksys::act::MotionType::Hover);

    mAttentionBinder.mReceived = false;
    mAttentionBinder.mLink.reset();
    // Bind to a base reference so the call stays virtual, as in the original.
    uking::act::AttentionBinder& binder = mAttentionBinder;
    binder.resetPayload();

    mSpeedVFR.value = 0.0f;
    mSpeedVFR.prev_value = 0.0f;

    uking::act::getActorRotationMatrix(&mRotation, mActor);

    mTimer.reset(-1.0f);

    mState = 0;

    playAS("Teba_BattleFly", true, 0, 0, -1.0f);
}

void NPCTebaApproachPlayer::leave_() {
    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        // Bind to a base reference so the call stays virtual, as in the original.
        uking::act::AttentionBinder& binder = mAttentionBinder;
        binder.resetPayload();
    }
}

// NON_MATCHING: codegen only. The original tail-calls AttentionBinder::receive() directly; because
// this tree's receive() returns int, the int-to-bool conversion is moved into the small
// receiveAttentionMessage() indirection so that handleMessage_() still ends in a tail call and
// keeps the same size. The same message is forwarded and the same value is returned.
bool NPCTebaApproachPlayer::handleMessage_(const ksys::Message& message) {
    if (mAttentionBinder.mReceived)
        return false;
    return receiveAttentionMessage(mAttentionBinder, message);
}

void NPCTebaApproachPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetFrame_s, "UpdateTargetFrame");
    getStaticParam(&mPlayerMaxHeight_s, "PlayerMaxHeight");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mTurnRadius_s, "TurnRadius");
    getStaticParam(&mReduceMaxSpeedChasePlayer_s, "ReduceMaxSpeedChasePlayer");
}

// NON_MATCHING: pure codegen differences. The compiler lays the approach-target branches out in a
// different order and reads the player/actor matrix rows with different instruction forms (the
// original keeps some of the copied rows alive across the timer update and reloads them as integer
// words), so block order and register allocation differ. The same operations in the same order are
// performed on the same data.
void NPCTebaApproachPlayer::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    if (mAttentionBinder.mReceived)
        mActor->emitBasicSigOn();

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);

    const sead::Matrix34f& player_mtx = accessor.getActorMtx();
    const sead::Vector3f player_pos{player_mtx.a[3], player_mtx.a[7], player_mtx.a[11]};
    const sead::Matrix34f& actor_mtx = mActor->getMtx();
    const sead::Vector3f actor_pos{actor_mtx.a[3], actor_mtx.a[7], actor_mtx.a[11]};

    mTimer.update();

    const f32 player_speed = ksys::act::acc::getVelocity(accessor).length();

    // Direction from the player that the NPC should keep while approaching.
    sead::Vector3f approach_dir;

    if (player_speed < 0.162f || mTimer.value <= sead::Mathf::epsilon()) {
        sead::Vector3f dir;
        f32 theta;
        if (player_speed >= 0.162f) {
            mTimer.reset(static_cast<f32>(*mUpdateTargetFrame_s));

            const sead::Matrix34f& pmtx = accessor.getActorMtx();
            const sead::Vector3f player_fwd{pmtx.a[2], pmtx.a[6], pmtx.a[10]};

            approach_dir.set(player_pos.x - actor_pos.x, 0.0f, player_pos.z - actor_pos.z);
            approach_dir.normalize();

            sead::Vector3f axis;
            f32 angle;
            ksys::util::calcRotationAxisAndAngle(&axis, &angle, player_fwd, approach_dir,
                                                 sead::Vector3f::ey);

            theta = axis.y >= 0.0f ? -sead::Mathf::pi() / 2 : sead::Mathf::pi() / 2;
            dir = player_fwd;
        } else {
            sead::Vector3f actor_fwd{actor_mtx.a[2], 0.0f, actor_mtx.a[10]};
            actor_fwd.normalize();

            approach_dir.set(actor_pos.x - player_pos.x, 0.0f, actor_pos.z - player_pos.z);
            approach_dir.normalize();

            sead::Vector3f axis;
            f32 angle;
            ksys::util::calcRotationAxisAndAngle(&axis, &angle, actor_fwd, approach_dir,
                                                 sead::Vector3f::ey);

            theta = axis.y >= 0.0f ? -sead::Mathf::pi() / 3 : sead::Mathf::pi() / 3;
            dir = approach_dir;
        }

        const f32 sin_theta = sead::Mathf::sin(theta);
        const f32 cos_theta = sead::Mathf::cos(theta);
        const f32 radius = *mTurnRadius_s;
        mTargetPos.set(player_pos.x + radius * (dir.x * cos_theta + dir.z * sin_theta),
                       player_pos.y + radius * dir.y,
                       player_pos.z + radius * (dir.z * cos_theta - dir.x * sin_theta));
    }

    // Reduce the walk speed the closer the NPC is to the player.
    const f32 dx = player_pos.x - actor_pos.x;
    const f32 dy = player_pos.y - actor_pos.y;
    const f32 dz = player_pos.z - actor_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    f32 move_speed = *mMaxMoveSpeed_s;
    f32 speed_reduction;
    if (distance > 50.0f) {
        move_speed *= 2.0f;
        speed_reduction = 0.0f;
    } else if (distance > 10.0f) {
        speed_reduction = 0.0f;
    } else {
        const f32 chase_distance = sead::Mathf::max(*mTurnRadius_s, distance);
        speed_reduction = *mReduceMaxSpeedChasePlayer_s / (chase_distance / *mTurnRadius_s);
    }
    mSpeedVFR.lerp(sead::Mathf::max(move_speed - speed_reduction, 0.1f) * 30.0f, 0.1f);

    // Turn the NPC's requested velocity towards the approach target, capped by the turn speed.
    const sead::Vector3f& cc_velocity = cc->mVelocity;
    sead::Vector3f to_target{mTargetPos.x - actor_pos.x, mTargetPos.y - actor_pos.y,
                             mTargetPos.z - actor_pos.z};
    to_target.normalize();

    const f32 dot = to_target.dot(cc_velocity);
    const f32 turn_speed = *mTurnSpeed_s;

    sead::Quatf rotation;
    if (dot + 1.0f <= sead::Mathf::epsilon()) {
        rotation.set(1.0f, 0.0f, 0.0f, 0.0f);
    } else {
        const sead::Vector3f axis = cc_velocity.cross(to_target);
        const f32 cos_turn = sead::Mathf::cos(turn_speed);
        f32 w;
        f32 ratio;
        if (cos_turn > dot) {
            const f32 sin_turn = sead::Mathf::sin(turn_speed);
            const f32 scale = sead::Mathf::sqrt(2.0f * (cos_turn + 1.0f));
            ratio = (1.0f / scale) * (sin_turn / sead::Mathf::sqrt(1.0f - dot * dot));
            w = scale * 0.5f;
        } else {
            const f32 scale = sead::Mathf::sqrt(2.0f * (dot + 1.0f));
            ratio = 1.0f / scale;
            w = scale * 0.5f;
        }
        rotation.set(w, axis.x * ratio, axis.y * ratio, axis.z * ratio);
    }

    sead::Vector3f front = cc_velocity;
    front.rotate(rotation);
    front.normalize();
    uking::act::setCharacterControllerFrontDir(cc, front);

    // The NPC should now keep its front direction.
    approach_dir = front;
    approach_dir.normalize();

    // Keep the NPC upright by aligning its rotation with gravity, projected on the plane
    // perpendicular to the front direction.
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    sead::Vector3f up_dir;
    ksys::util::projectOnPlane(&up_dir, up, approach_dir);
    up_dir.normalize();

    uking::act::rotateMtx33TowardsDirAtSpeed(&mRotation, approach_dir, up_dir, true,
                                             sead::Mathf::deg2rad(20.0f));
    uking::act::setCharacterControllerRotationMatrix(&mRotation, cc);

    cc->setSpeed(mSpeedVFR.value);
}

}  // namespace uking::action
