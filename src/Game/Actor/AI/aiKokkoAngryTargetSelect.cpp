#include "Game/Actor/AI/aiKokkoAngryTargetSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

KokkoAngryTargetSelect::KokkoAngryTargetSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KokkoAngryTargetSelect::~KokkoAngryTargetSelect() = default;

bool KokkoAngryTargetSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool KokkoAngryTargetSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool KokkoAngryTargetSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The address of the noticed actor links is materialised
// directly as the call argument instead of being advanced in place first, and the mask of all
// flags is loaded with a different immediate form. The calls, the conditions and the results are
// identical.
void KokkoAngryTargetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        auto* links = &enemy->mNoticedActorLinks;

        // If the Kokko has not noticed anyone yet (no link has any of the flags set), there is no
        // target; otherwise the first noticed actor decides.
        constexpr u16 cAnyNoticedFlags = 0xffff;
        auto* link = uking::act::noNoticedActorLinkHasFlags(links, cAnyNoticedFlags) ?
                         &sEmptyTargetLink :
                         &links->links[0].link;
        if (ksys::act::isEnemyProfile(link))
            changeChild("敵", params);
        else
            changeChild("プレイヤー", params);
    } else if (ksys::act::isEnemyProfile(&sEmptyTargetLink)) {
        changeChild("敵", params);
    } else {
        changeChild("プレイヤー", params);
    }
}

void KokkoAngryTargetSelect::calc_() {}

void KokkoAngryTargetSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KokkoAngryTargetSelect::loadParams_() {}

}  // namespace uking::ai
