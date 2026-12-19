#include "Game/Actor/AI/aiGolfBallRoot.h"
#include <gfx/seadCamera.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

GolfBallRoot::GolfBallRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GolfBallRoot::~GolfBallRoot() = default;

bool GolfBallRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GolfBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void GolfBallRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolfBallRoot::loadParams_() {
    getStaticParam(&mIntSmashJudgeFrame_s, "IntSmashJudgeFrame");
    getStaticParam(&mIntSmashContinueFrame_s, "IntSmashContinueFrame");
    getStaticParam(&mFloatJudgeSmash_s, "FloatJudgeSmash");
    getStaticParam(&mFloatJudgeStop_s, "FloatJudgeStop");
}

// NON_MATCHING: the inlined quaternion-to-matrix construction is scalarised instead of vectorised
// and values are kept in different temporaries, which changes the instruction scheduling and
// stack layout; the operations, call order and stored values are identical. Codegen only.
void GolfBallRoot::setupSmashCamera() {
    const f32 speed = mActor->getVelocity().length();

    // Horizontal direction of the ball's velocity.
    sead::Vector3f dir = mActor->getVelocity();
    dir.y = 0.0f;
    dir.normalize();

    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f goal_dir{mGoalPos.x - actor_pos.x, 0.0f, mGoalPos.z - actor_pos.z};
    goal_dir.normalize();

    // Select the camera pattern from the angle between the velocity and the goal.
    const f32 angle = sead::Mathf::atan2(dir.cross(goal_dir).length(), dir.dot(goal_dir));
    s32 pattern;
    if (angle > sead::Mathf::deg2rad(60.0f))
        pattern = 0;
    else if (speed > 2.0f)
        pattern = 2;
    else
        pattern = speed > 1.0f ? 1 : 0;

    mgr->setS32(pattern, "MiniGame_SmashGolf_SmashCameraPattern");

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityNPC);

    // Rotation that aligns the +Z axis with the ball's horizontal direction, so camera
    // offsets can be expressed relative to the ball's travel direction.
    sead::Quatf quat;
    quat.makeVectorRotation(sead::Vector3f::ez, dir);
    sead::Matrix34f mtx;
    mtx.fromQuat(quat);

    const sead::Vector3f right = mtx.getBase(0);
    const sead::Vector3f up = mtx.getBase(1);

    const sead::Vector3f camera_diff =
        uking::act::getDefaultCamera()->getPos() - uking::act::getPlayerPosition();
    const f32 side = right.dot(camera_diff) >= 0.0f ? 1.0f : -1.0f;
    mSmashCameraSideSign = side;

    const f32 camera_dist = (speed - 1.0f) * 50.0f + 30.0f;

    if (pattern == 2) {
        const sead::Vector3f ahead = dir * (camera_dist / 3.0f);

        sead::Vector3f vel_dir = mActor->getVelocity();
        vel_dir.normalize();
        sead::Vector3f look_offset = vel_dir * vel_dir.dot(ahead);
        look_offset.y *= 0.4f;

        sead::Vector3f pos2 = actor_pos + ahead + right * (camera_dist / 20.0f * side);

        sead::Vector3f start = uking::act::getPlayerPosition();
        start.y += 10.0f;
        sead::Vector3f end = pos2;
        end.y += 10.0f;
        query.setStart(start);
        query.setEnd(end);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
            query.getHitPosition(&start);
        else
            start = end;

        end = start;
        end.y -= 22.0f;
        query.setStart(start);
        query.setEnd(end);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
            query.getHitPosition(&pos2);
        else
            pos2 = end;
        pos2.y += 0.5f;

        mSmashCameraPos2 = pos2;
        mgr->setVec3f(mSmashCameraPos2, "MiniGame_SmashGolf_CameraPos2");

        const sead::Vector3f target = actor_pos + look_offset;
        mSmashCamera2LookOffset = target - pos2;
        mSmashCamera2LookOffsetDelta = dir * -3.0f;

        sead::Vector3f look_dir = mSmashCamera2LookOffset;
        look_dir.normalize();
        sead::Vector3f look_dir2 = look_dir + mSmashCamera2LookOffsetDelta;
        look_dir2.normalize();

        sead::Quatf quat2;
        quat2.makeVectorRotation(look_dir, look_dir2);
        sead::Matrix34f mtx2;
        mtx2.fromQuat(quat2);

        sead::Vector3f at2;
        at2.setRotated(mtx2, mSmashCamera2LookOffset);
        at2 += pos2;
        mgr->setVec3f(at2, "MiniGame_SmashGolf_CameraAt2");
        mgr->setS32(13, "MiniGame_SmashGolf_Camera2FrameCount");
    }

    if (pattern != 0) {
        sead::Vector3f pos1 = actor_pos + right * (side * 4.0f) + up * (speed * 0.4f) +
                              dir * (camera_dist * 6.0f / 10.0f);

        sead::Vector3f start = uking::act::getPlayerPosition();
        start.y += 20.0f;
        sead::Vector3f end = pos1;
        query.setStart(start);
        query.setEnd(end);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
            sead::Vector3f hit;
            query.getHitPosition(&hit);
            sead::Vector3f push_dir = start - pos1;
            push_dir.normalize();
            pos1 = hit + push_dir * 3.0f;
        }

        mgr->setVec3f(pos1, "MiniGame_SmashGolf_CameraPos1");
        mSmashCameraPos1 = pos1;
        mgr->setS32(45, "MiniGame_SmashGolf_Camera1FrameCount");
    }

    const f32 max_dist = sead::Mathf::max(camera_dist, 10.0f);
    sead::Vector3f pos0 = actor_pos + right * (max_dist * 0.25f * side) + dir * (max_dist * 1.25f);
    pos0.y += max_dist / 5.0f;

    sead::Vector3f start = uking::act::getPlayerPosition();
    start.y += 20.0f;
    sead::Vector3f end = pos0;
    query.setStart(start);
    query.setEnd(end);
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        query.getHitPosition(&pos0);

    sead::Vector3f to_start = start - pos0;
    to_start.normalize();
    pos0 += to_start * (speed * 7.0f);

    const sead::Vector3f at0 = uking::act::getPlayerPosition() + dir * (max_dist / 5.0f * 4.0f);
    mgr->setVec3f(pos0, "MiniGame_SmashGolf_CameraPos0");
    mgr->setVec3f(at0, "MiniGame_SmashGolf_CameraAt0");
}

}  // namespace uking::ai
