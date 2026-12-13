#include "Game/Actor/AI/aiSeqTrgPartsNotice.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

SeqTrgPartsNotice::SeqTrgPartsNotice(const InitArg& arg) : SeqTwoAction(arg) {}

SeqTrgPartsNotice::~SeqTrgPartsNotice() {
    // Keep the destructor out of line so the compiler emits the class's vtable update.
    asm volatile("" ::: "memory");
}

bool SeqTrgPartsNotice::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void SeqTrgPartsNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);
}

void SeqTrgPartsNotice::calc_() {
    if (isFinished())
        return;
    if (isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (*mIsFinishByNoNoticeActionEnd_s) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
            return;
        }
    } else if (child->isChangeable() && isCurrentChild("先行動")) {
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy) {
            const sead::SafeString& parts_name = mPartsName_s;
            auto& parts = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), parts_name);
            if (!parts.hasProcInCalcState()) {
                changeChild("後行動");
                return;
            }

            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&parts, &accessor);
            if (accessor.checkFlag2(25)) {
                changeChild("後行動");
                return;
            }
        }
    }

    SeqTwoAction::calc_();
}

void SeqTrgPartsNotice::leave_() {
    SeqTwoAction::leave_();
}

void SeqTrgPartsNotice::loadParams_() {
    SeqTwoAction::loadParams_();
    // Forces this address to be computed before the first getStaticParam call, as in the original.
    const bool** is_finish_by_no_notice_action_end = &mIsFinishByNoNoticeActionEnd_s;
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(is_finish_by_no_notice_action_end, "IsFinishByNoNoticeActionEnd");
}

}  // namespace uking::ai
