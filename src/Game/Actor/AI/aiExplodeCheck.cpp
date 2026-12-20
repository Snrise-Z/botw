#include "Game/Actor/AI/aiExplodeCheck.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

ExplodeCheck::ExplodeCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ExplodeCheck::~ExplodeCheck() = default;

bool ExplodeCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ExplodeCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* life = getActor()->getLife(); !life || *life > 0) {
        if (auto* chemical = getActor()->getChemicalStuff()) {
            if (chemical->mElementState == ksys::act::ElementState::Ignited ||
                (chemical->mStatusFlags & 0x10) != 0)
                return changeChild("爆発", params);
        }
        changeChild("通常", params);
        return;
    }

    changeChild("爆発", params);
}

void ExplodeCheck::calc_() {
    if (!isCurrentChild("通常"))
        return;

    if (auto* life = getActor()->getLife(); !life || *life > 0) {
        if (auto* chemical = getActor()->getChemicalStuff()) {
            if (chemical->mElementState == ksys::act::ElementState::Ignited ||
                (chemical->mStatusFlags & 0x10) != 0)
                changeChild("爆発");
        }
        return;
    }

    changeChild("爆発");
}

void ExplodeCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool ExplodeCheck::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool ExplodeCheck::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool ExplodeCheck::isChangeable() const {
    return isCurrentChild("通常") && getCurrentChild()->isChangeable();
}

void ExplodeCheck::loadParams_() {}

}  // namespace uking::ai
