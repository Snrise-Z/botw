#include "Game/Actor/AI/aiIsPlacementAreaEnemy.h"

#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

IsPlacementAreaEnemy::IsPlacementAreaEnemy(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

IsPlacementAreaEnemy::~IsPlacementAreaEnemy() = default;

bool IsPlacementAreaEnemy::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool IsPlacementAreaEnemy::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool IsPlacementAreaEnemy::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IsPlacementAreaEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    auto* mgr = AutoPlacementMgr::instance();

    bool is_forbidden = false;
    if (mgr) {
        switch (*mCheckType_s) {
        case 1:
            is_forbidden = mgr->isPosInNonAutoPlacementArea(pos, 0);
            break;
        case 0:
            is_forbidden =
                mgr->isPosInNonAutoPlacementArea(pos, 0) || mgr->isNonAutoPlacement(pos, true);
            break;
        case 2:
            is_forbidden = mgr->isNonAutoPlacement(pos, true);
            break;
        default:
            break;
        }
    }

    if (is_forbidden)
        changeChild("禁止", nullptr);
    else
        changeChild("許可", nullptr);
}

void IsPlacementAreaEnemy::calc_() {
    // Whether the enemy may remain at its current position.
    bool is_allowed = true;
    {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        if (auto* mgr = AutoPlacementMgr::instance()) {
            switch (*mCheckType_s) {
            case 1:
                is_allowed = !mgr->isPosInNonAutoPlacementArea(pos, 0);
                break;
            case 0:
                is_allowed = !mgr->isPosInNonAutoPlacementArea(pos, 0) &&
                             !mgr->isNonAutoPlacement(pos, true);
                break;
            case 2:
                is_allowed = !mgr->isNonAutoPlacement(pos, true);
                break;
            default:
                break;
            }
        }
    }

    const auto* child = getCurrentChild();
    if (isCurrentChild("許可")) {
        if (!is_allowed && child->isChangeable())
            changeChild("禁止", nullptr);
    } else if (isCurrentChild("禁止")) {
        if (is_allowed && child->isChangeable())
            changeChild("許可", nullptr);
    }
}

void IsPlacementAreaEnemy::leave_() {
    ksys::act::ai::Ai::leave_();
}

void IsPlacementAreaEnemy::loadParams_() {
    getStaticParam(&mCheckType_s, "CheckType");
}

}  // namespace uking::ai
