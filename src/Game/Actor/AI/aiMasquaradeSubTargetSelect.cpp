#include "Game/Actor/AI/aiMasquaradeSubTargetSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// Noticed-actor link flag that is set when the actor was noticed while wearing a mask.
static constexpr u16 cMaskedFlag = 0x8;

MasquaradeSubTargetSelect::MasquaradeSubTargetSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MasquaradeSubTargetSelect::~MasquaradeSubTargetSelect() = default;

bool MasquaradeSubTargetSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool MasquaradeSubTargetSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool MasquaradeSubTargetSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MasquaradeSubTargetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    const bool is_masked =
        links && uking::act::hasProcLinkWithFlags(links, mTargetActor_d, cMaskedFlag, false);

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mTargetActor_d, "TargetActor", -1);

    sead::Vector3f target_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);

    if (is_masked)
        changeChild("マスクだった", &pack);
    else
        changeChild("マスクではなかった", &pack);
}

void MasquaradeSubTargetSelect::calc_() {}

void MasquaradeSubTargetSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MasquaradeSubTargetSelect::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
