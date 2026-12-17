#include "Game/Actor/AI/aiPartsNoticeSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

PartsNoticeSelect::PartsNoticeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// Keep the destructor out of line so the compiler emits the class's vtable update.
PartsNoticeSelect::~PartsNoticeSelect() {
    asm volatile("" ::: "memory");
}

bool PartsNoticeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PartsNoticeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isPartsActorCalcAndFlagged())
        changeChild("パーツ気づき", params);
    else
        changeChild("パーツ通常", params);
}

void PartsNoticeSelect::calc_() {
    if (!getCurrentChild()->isChangeable())
        return;

    const bool is_notice_child = isCurrentChild("パーツ気づき");
    const bool is_flagged = isPartsActorCalcAndFlagged();
    if (is_notice_child) {
        if (!is_flagged)
            changeChild("パーツ通常");
    } else if (is_flagged) {
        changeChild("パーツ気づき");
    }
}

void PartsNoticeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference (the zero-initialising stores of the local variables are
// scheduled in a different order); the instructions are otherwise identical.
bool PartsNoticeSelect::isPartsActorCalcAndFlagged() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy == nullptr)
        return false;

    const sead::SafeString& parts_name = mPartsName_s;
    ksys::act::ActorLinkConstDataAccess accessor;
    auto& parts = ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_name);
    ksys::act::acquireActor(&parts, &accessor);
    return accessor.isStateCalc() && accessor.checkFlag2(25);
}

bool PartsNoticeSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PartsNoticeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void PartsNoticeSelect::loadParams_() {
    getStaticParam(&mPartsName_s, "PartsName");
}

}  // namespace uking::ai
