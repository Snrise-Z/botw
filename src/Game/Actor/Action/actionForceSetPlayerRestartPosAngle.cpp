#include "Game/Actor/Action/actionForceSetPlayerRestartPosAngle.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

ForceSetPlayerRestartPosAngle::ForceSetPlayerRestartPosAngle(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForceSetPlayerRestartPosAngle::~ForceSetPlayerRestartPosAngle() = default;

bool ForceSetPlayerRestartPosAngle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceSetPlayerRestartPosAngle::oneShot_() {
    setPlayerRestartPosFromLinkObj();
    return true;
}

// NON_MATCHING: the compiler copies the referenced position vector to the stack in a different
// order (the z component is copied before the x and y components); the copied values are
// identical.
void ForceSetPlayerRestartPosAngle::setPlayerRestartPosFromLinkObj() {
    auto* actor = mActor;
    ksys::act::BaseProcLink* link = ksys::act::getBaseProcLinkForActorOrDummy(actor);
    if (!link->hasProcInCalcState())
        return;

    ksys::map::Object* obj = ksys::act::findLinkReferenceObj(actor, mAnchorName_d, mUniqueName_d);
    if (!obj) {
        sead::FixedSafeString<128> name;
        name.appendWithFormat("%s", mAnchorName_d.cstr());
        if (!mUniqueName_d.isEmpty())
            name.appendWithFormat("(ユニーク名：%s)", mUniqueName_d.cstr());
        SEAD_ASSERT_MSG(obj, "%s", name.cstr());

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        return;
    }

    auto* player_info = uking::act::PlayerInfo::instance();
    if (!player_info)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&player_info->getPlayerLink(), &accessor);

    sead::Vector3f pos = obj->getTranslate();
    uking::act::PlayerBase::setRestartBuf(accessor, &pos, sead::Mathf::rad2deg(obj->getRotate().y));
}

void ForceSetPlayerRestartPosAngle::loadParams_() {
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

}  // namespace uking::action
