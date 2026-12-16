#include "Game/Actor/AI/aiHiddenOctarockSearchTarget.h"

#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"
#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetNotSpAttackingFilter.h"
#include "Game/Actor/AI/aiIsEnemySearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HiddenOctarockSearchTarget::HiddenOctarockSearchTarget(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

HiddenOctarockSearchTarget::~HiddenOctarockSearchTarget() = default;

bool HiddenOctarockSearchTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HiddenOctarockSearchTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("飛び出す", params);
}

void HiddenOctarockSearchTarget::leave_() {
    mActor->requestNoticeUIState(0, 0.0f);
}

// NON_MATCHING: pure stack frame layout difference. The target position vector, the InlineParamPack
// and the temporary safe string are assigned different offsets within the same frame (the string
// temporary is moved by 0x10, the pack sits at the other end of the frame); every instruction,
// branch and value is identical.
void HiddenOctarockSearchTarget::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("飛び出す")) {
            mActor->requestNoticeUIState(2, 0.0f);
            changeChild("出現待機", nullptr);
        } else if (isCurrentChild("出現待機")) {
            setFailed();
        } else if (isCurrentChild("気づき")) {
            setFinished();
        }
    } else if (child->isChangeable() && !isCurrentChild("気づき")) {
        sead::Vector3f target_pos;
        if (getTargetAwarenessPos(&target_pos)) {
            mActor->requestNoticeUIState(4, 0.0f);

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("気づき", &pack);
        }
    }

    if (checkASTriggerEvent(mActor, 0x3b, nullptr, 0, 0)) {
        if (isCurrentChild("飛び出す"))
            mActor->requestNoticeUIState(2, 0.0f);
    }
}

// NON_MATCHING: pure codegen difference. The result keeps a different register assignment (it is
// carried in a callee-saved register and moved to the return register in a shared epilogue instead
// of being written to the return register on each exit path), which also keeps the failure exits
// from sharing the epilogue's zero return. The two identical filter-success tails are moreover
// merged into a single position store block instead of being duplicated. Every evaluated value and
// branch is identical.
bool HiddenOctarockSearchTarget::getTargetAwarenessPos(sead::Vector3f* out) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    if (auto* sight = awareness->getSensor(0)) {
        if (sight->getSourcePool().isBufferReady() && sight->getSourcePool().getNumSources() >= 1 &&
            sight->getSourcePool().getSource(0)->getNoticeLevel() >= 2) {
            IsEnemyRaceSearchTargetFilter filter(mActor);
            if (auto* sensor = awareness->getSensor(0)) {
                if (auto* source = sensor->getSourcePool().getNextSource(&filter)) {
                    if (out)
                        *out = source->getLastPos();
                    return true;
                }
            }
        }
    }

    if (auto* sense = awareness->getSensor(2)) {
        if (sense->getSourcePool().getNumSources() >= 1) {
            if (auto* source = sense->getSourcePool().getSource(0)) {
                if (*mNoticeTerrorLevel_s <= source->getTerrorLevel()) {
                    if (out)
                        *out = source->getLastPos();
                    return true;
                }
            }
        }
    }

    if (auto* hearing = awareness->getSensor(1)) {
        if (hearing->getSourcePool().isBufferReady() &&
            hearing->getSourcePool().getNumSources() >= 1 &&
            hearing->getSourcePool().getSource(0)->getNoticeLevel() >= 2) {
            IsEnemySearchTargetFilter filter(mActor);
            if (auto* sensor = awareness->getSensor(1)) {
                if (auto* source = sensor->getSourcePool().getNextSource(&filter)) {
                    if (out)
                        *out = source->getLastPos();
                    return true;
                }
            }
        }
    }

    f32 worry_range = *mNoticeWorryRange_s;
    if (worry_range < 0.0f) {
        auto* worry_awareness = mActor->getAwareness();
        if (!worry_awareness)
            return false;

        ksys::act::AwarenessWorrySensorParam param;
        auto* worry = static_cast<ksys::act::AwarenessWorrySensor*>(worry_awareness->getSensor(3));
        worry_range = worry && worry->getParam(&param) ? param.mRadius : 0.0f;
    }
    if (!(worry_range > 0.0f))
        return false;

    IsEnemyRaceSearchTargetNotSpAttackingFilter filter(mActor);
    if (auto* worry = awareness->getSensor(3)) {
        if (auto* source = worry->getSourcePool().getNextSource(&filter)) {
            if (source->getDistance() <= worry_range) {
                if (out)
                    *out = source->getLastPos();
                return true;
            }
        }
    }
    return false;
}

void HiddenOctarockSearchTarget::loadParams_() {
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mNoticeWorryRange_s, "NoticeWorryRange");
}

}  // namespace uking::ai
