#include "Game/Actor/AI/aiSiteBossSmallDamageRoot.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SiteBossSmallDamageRoot::SiteBossSmallDamageRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossSmallDamageRoot::~SiteBossSmallDamageRoot() = default;

bool SiteBossSmallDamageRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossSmallDamageRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* damage_mgr = uking::act::getDamageMgrDerived(mActor)) {
        // The result is not used; the call is kept because the original makes it too.
        damage_mgr->getDamageType();
        if (damage_mgr->checkDamageFlags(1))
            changeChild("大ダメージ", nullptr);
        else
            changeChild("小ダメージ", nullptr);
    }

    mFlags.set(Flag::Changeable);
}

void SiteBossSmallDamageRoot::calc_() {}

bool SiteBossSmallDamageRoot::isFinished() const {
    if (getCurrentChild() && getCurrentChild()->isFinished())
        return true;

    return ksys::act::ai::Ai::isFinished();
}

void SiteBossSmallDamageRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossSmallDamageRoot::loadParams_() {}

}  // namespace uking::ai
