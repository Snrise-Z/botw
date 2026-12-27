#include "Game/Actor/Player/Action/actionPlayerAnchorMove.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

PlayerAnchorMove::PlayerAnchorMove(const InitArg& arg) : PlayerGuidedMove(arg) {}

PlayerAnchorMove::~PlayerAnchorMove() = default;

bool PlayerAnchorMove::init_(sead::Heap* heap) {
    return PlayerGuidedMove::init_(heap);
}

void PlayerAnchorMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerGuidedMove::enter_(params);
}

void PlayerAnchorMove::leave_() {
    PlayerGuidedMove::leave_();
}

void PlayerAnchorMove::loadParams_() {
    PlayerGuidedMove::loadParams_();
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

void PlayerAnchorMove::calc_() {
    PlayerGuidedMove::calc_();
}

// NON_MATCHING: The null index argument is prepared before the unique name, and the map
// object's Z coordinate is copied before the X/Y pair rather than after it.
bool PlayerAnchorMove::getTargetPos(sead::Vector3f* pos) {
    auto* link = ksys::act::getBaseProcLinkForActorOrDummy(mActor);
    if (auto* obj = ksys::act::findLinkReferenceObj(link, mAnchorName_d, mUniqueName_d, nullptr)) {
        pos->set(obj->getTranslate());
    } else {
        sead::FixedSafeString<128> msg;
        if (!mUniqueName_d.isEmpty())
            msg.appendWithFormat("(ユニーク名：%s)", mUniqueName_d.cstr());

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        accessor.getActorMtx().getTranslation(*pos);
    }
    return true;
}

}  // namespace uking::action
