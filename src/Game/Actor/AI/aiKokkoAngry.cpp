#include "Game/Actor/AI/aiKokkoAngry.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::ai {

KokkoAngry::KokkoAngry(const InitArg& arg) : CreateActorWithTarget(arg) {}

KokkoAngry::~KokkoAngry() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->mInterestTargetFlags.isOnBit(6)) {
        ksys::gdt::setBoolByKey(false, "Kokko_Event_Running", false);
        if (auto* group = ksys::snd::getBgmGroup())
            group->setBgmEnabled(false);
    }
}

bool KokkoAngry::init_(sead::Heap* heap) {
    return CreateActorWithTarget::init_(heap);
}

void KokkoAngry::enter_(ksys::act::ai::InlineParamPack* params) {
    CreateActorWithTarget::enter_(params);
}

void KokkoAngry::leave_() {
    CreateActorWithTarget::leave_();
}

void KokkoAngry::loadParams_() {
    CreateActorWithTarget::loadParams_();
}

// NON_MATCHING: The compiler saves an extra register around the link lookup and passes
// the all-flags mask with zero rather than sign extension. Only its low 16 bits are used.
sead::Vector3f KokkoAngry::getTargetPos() const {
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    constexpr u16 cAnyNoticedFlags = 0xffff;
    auto* link =
        enemy && !act::noNoticedActorLinkHasFlags(&enemy->mNoticedActorLinks, cAnyNoticedFlags) ?
            &enemy->mNoticedActorLinks.links[0].link :
            &sEmptyTargetLink;

    if (ksys::act::acquireActor(link, &accessor))
        return accessor.getActorMtx().getTranslation();
    const auto& mtx = mActor->getMtx();
    return mtx.getTranslation() + mtx.getBase(2);
}

}  // namespace uking::ai
