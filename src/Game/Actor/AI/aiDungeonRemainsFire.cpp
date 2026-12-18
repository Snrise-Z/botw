#include "Game/Actor/AI/aiDungeonRemainsFire.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/StagePreActorCache.h"

namespace uking::ai {

DungeonRemainsFire::DungeonRemainsFire(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// Kept non-empty: the original destructor updates the vtable pointer before calling the base
// destructor, which the compiler only emits when the body is not empty.
DungeonRemainsFire::~DungeonRemainsFire() {
    ;
}

bool DungeonRemainsFire::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The compiler merges the element stores of the matrix copies into
// wider stores and schedules the rotation arithmetic and the matrix initialisation stores in a
// different order, which also shifts some stack slots. Arithmetic, control flow and the function
// size are the same.
void DungeonRemainsFire::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::map::Rail* rail =
        ksys::StagePreActorCache::instance()->getPlacement18()->getRail(mRailName_s);
    if (!rail) {
        setFailed();
        return;
    }

    // Until the rail points are read, use the actor's current position for all of them.
    for (s32 i = 0; i < 3; ++i) {
        mRailMtx[i].makeT(getActor()->getMtx().getTranslation());
    }

    const s32 num_points = rail->getNumPoints();
    if (num_points < 3) {
        setFailed();
        return;
    }

    // The fire has to face the opposite way of the rail point, so turn it around the Y axis.
    sead::Matrix33f flip;
    flip.makeR(sead::Vector3f(0.0f, sead::Mathf::pi(), 0.0f));

    for (s32 i = 0; i < num_points; ++i) {
        if (!rail->getPoint(i))
            continue;

        const sead::Vector3f trans = rail->getPointTranslate(i);
        sead::Matrix33f rot;
        rot.makeR(rail->getPointRotate(i));
        sead::Matrix33f flipped;
        flipped.setMul(rot, flip);

        if (i == 0) {
            mRailMtx[0] = sead::Matrix34f(flipped, trans);
            getActor()->setMatrix(trans, flipped, nullptr);
            getActor()->actorPhysicsSetFlag2();
        } else if (i == 1) {
            mRailMtx[1] = sead::Matrix34f(flipped, trans);
        } else if (i == 2) {
            mRailMtx[2] = sead::Matrix34f(flipped, trans);
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mRailMtx[0].getTranslation(), "TargetPos", -1);
    pack.addVec3(mRailMtx[0].getBase(1), "AxisY", -1);
    pack.addVec3(mRailMtx[0].getBase(2), "AxisZ", -1);
    changeChild("停止", &pack);
}

// NON_MATCHING: codegen only. The compiler lays out the blocks of the interpolation branch in a
// different order, selects the target point transform with arithmetic instead of a branch and
// assigns different stack slots; the arithmetic and the control flow are the same.
void DungeonRemainsFire::calc_() {
    if (isFailed())
        return;

    // The angle by which the up direction of the static compound has been turned around the Z
    // axis decides how far along the rail the fire is.
    f32 angle = 0.0f;
    if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr()) {
        const sead::Vector3f up(0.0f, 1.0f, 0.0f);
        sead::Vector3f dir = sc_mgr->getRotatedDir(sc_mgr->getBodyGroup(0), up);
        dir.normalize();

        const f32 dot = dir.dot(up);
        const f32 abs_angle = sead::Mathf::acos(sead::Mathf::clamp(dot, -0.999999f, 0.999999f));

        // Sign the angle by the side the up direction was turned to.
        sead::Vector2f up_2d(up.x, up.y);
        up_2d.normalize();
        sead::Vector2f dir_2d(dir.x, dir.y);
        dir_2d.normalize();
        const f32 cross = up_2d.cross(dir_2d);

        angle = abs_angle * (cross >= 0.0f ? 1.0f : -1.0f);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        // The movement is over: keep the fire where the actor currently is.
        ksys::act::ai::InlineParamPack pack;
        const sead::Matrix34f& mtx = getActor()->getMtx();
        pack.addVec3(mtx.getTranslation(), "TargetPos", -1);
        pack.addVec3(mtx.getBase(1), "AxisY", -1);
        pack.addVec3(mtx.getBase(2), "AxisZ", -1);
        changeChild("停止", &pack);
        return;
    }

    // Progress along the rail; a half turn maps to the whole rail.
    const f32 progress = angle / sead::Mathf::piHalf();
    const f32 abs_progress = sead::Mathf::abs(progress);
    if (abs_progress < 0.99f && abs_progress > 0.005f) {
        const sead::Matrix34f* to = progress > 0.0f ? &mRailMtx[2] : &mRailMtx[1];

        sead::Matrix34f mtx;
        mtx.slerpTo(mRailMtx[0], *to, abs_progress);

        sead::Vector3f pos = mRailMtx[0].getTranslation();
        pos += (to->getTranslation() - mRailMtx[0].getTranslation()) * abs_progress;

        if (isCurrentChild("移動")) {
            getCurrentChild()->setDynamicParam(pos, "TargetPos");
            getCurrentChild()->setDynamicParam(mtx.getBase(1), "AxisY");
            getCurrentChild()->setDynamicParam(mtx.getBase(2), "AxisZ");
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        pack.addVec3(mtx.getBase(1), "AxisY", -1);
        pack.addVec3(mtx.getBase(2), "AxisZ", -1);
        changeChild("移動", &pack);
        return;
    }

    // The fire is at the start or at the end of the rail, so snap to the closest point transform.
    if (isCurrentChild("停止"))
        return;

    const sead::Matrix34f* mtx;
    if (progress <= -0.99f)
        mtx = &mRailMtx[1];
    else if (progress >= 0.99f)
        mtx = &mRailMtx[2];
    else
        mtx = &mRailMtx[0];

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mtx->getTranslation(), "TargetPos", -1);
    pack.addVec3(mtx->getBase(1), "AxisY", -1);
    pack.addVec3(mtx->getBase(2), "AxisZ", -1);
    changeChild("停止", &pack);
}

void DungeonRemainsFire::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRemainsFire::loadParams_() {
    getStaticParam(&mRailName_s, "RailName");
}

}  // namespace uking::ai
