#include "Game/Actor/AI/aiShootingStarRoot.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldShootingStarMgr.h"

namespace uking::ai {

ShootingStarRoot::ShootingStarRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ShootingStarRoot::~ShootingStarRoot() = default;

bool ShootingStarRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ShootingStarRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::world::Manager* manager = ksys::world::Manager::instance();
    if (!manager)
        return;

    ksys::world::ShootingStarMgr* star_mgr = manager->getShootingStarMgr();
    if (!star_mgr)
        return;

    if (!star_mgr->isStarPositionValid()) {
        changeChild("飛んでいく");
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(-sead::Vector3f::ey, "HitGroundAngle", -1);
    changeChild("光の柱を出す", &pack);
}

// NON_MATCHING: codegen only. The velocity components are kept in different registers and stored
// separately instead of with a merged store, and one component of the negated Y unit vector is
// negated by flipping its sign bit instead of with a float negation. The values and behaviour are
// identical.
void ShootingStarRoot::calc_() {
    if (isFinished() || isFailed())
        return;

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    if (pos.z > 3000.0f) {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFailed();
    } else if (pos.x < -4000.0f) {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFailed();
    } else if (pos.x > 4000.0f) {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFailed();
    } else if (pos.z < -3000.0f) {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        setFailed();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("飛んでいく")) {
            if (child->isFinished()) {
                ksys::act::ai::InlineParamPack pack;

                sead::Vector3f angle;
                if (mActor->getVelocity().x == 0.0f && mActor->getVelocity().y == 0.0f &&
                    mActor->getVelocity().z == 0.0f)
                    angle = -sead::Vector3f::ey;
                else
                    angle = mActor->getVelocity();

                pack.addVec3(angle, "HitGroundAngle", -1);
                changeChild("光の柱を出す", &pack);
            } else {
                mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
                setFinished();
            }
        } else if (isCurrentChild("光の柱を出す")) {
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            setFinished();
        }
    } else {
        // The original evaluates isChangeable() here even though its result is unused.
        child->isChangeable();
    }
}

void ShootingStarRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ShootingStarRoot::loadParams_() {}

}  // namespace uking::ai
