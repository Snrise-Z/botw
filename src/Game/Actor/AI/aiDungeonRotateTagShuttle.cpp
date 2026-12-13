#include "Game/Actor/AI/aiDungeonRotateTagShuttle.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DungeonRotateTagShuttle::DungeonRotateTagShuttle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonRotateTagShuttle::~DungeonRotateTagShuttle() = default;

bool DungeonRotateTagShuttle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the original chooses the branch on the < 0 result, ours on the >= 0 result; the
// comparison is equivalent but the float branch structure differs.
void DungeonRotateTagShuttle::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 init_rad = *mInitDgnRotRad_m;
    if (init_rad < 0.0f)
        changeChild("時計回り回転後待機");
    else if (init_rad > 0.0f)
        changeChild("反時計回り回転後待機");

    mIsReverse = false;
}

// NON_MATCHING: equivalent float comparison branch structure; the original branches on the < 0
// result, ours re-tests the >= 0 result.
void DungeonRotateTagShuttle::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();
    const bool is_reverse = actor->checkBasicSig() || mIsReverse;

    if (*mInitDgnRotRad_m < 0.0f) {
        if (is_reverse) {
            if (isCurrentChild("時計回り回転後待機"))
                changeChild("反時計回り回転");
        } else {
            if (isCurrentChild("反時計回り回転後待機"))
                changeChild("時計回り回転");
        }
    } else {
        if (!is_reverse) {
            if (isCurrentChild("時計回り回転後待機"))
                changeChild("反時計回り回転");
        } else {
            if (isCurrentChild("反時計回り回転後待機"))
                changeChild("時計回り回転");
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("反時計回り回転"))
            changeChild("反時計回り回転後待機");
        else if (isCurrentChild("時計回り回転"))
            changeChild("時計回り回転後待機");
    }
}

void DungeonRotateTagShuttle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagShuttle::loadParams_() {
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
}

}  // namespace uking::ai
