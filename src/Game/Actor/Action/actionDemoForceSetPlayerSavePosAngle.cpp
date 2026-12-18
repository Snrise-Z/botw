#include "Game/Actor/Action/actionDemoForceSetPlayerSavePosAngle.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

DemoForceSetPlayerSavePosAngle::DemoForceSetPlayerSavePosAngle(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DemoForceSetPlayerSavePosAngle::~DemoForceSetPlayerSavePosAngle() = default;

bool DemoForceSetPlayerSavePosAngle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoForceSetPlayerSavePosAngle::oneShot_() {
    setPlayerSavePosFromLinkedObj();
    return true;
}

void DemoForceSetPlayerSavePosAngle::loadParams_() {
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

// NON_MATCHING: the compiler copies the referenced position vector to the stack in a different
// order (the z component is copied before the x and y components); the copied values are
// identical.
void DemoForceSetPlayerSavePosAngle::setPlayerSavePosFromLinkedObj() {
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

    const sead::Vector3f pos = obj->getTranslate();
    ksys::gdt::setFlag_PlayerSavePos(pos, false);
    ksys::gdt::setFlag_PlayerSavePosAngleYDegree(sead::Mathf::rad2deg(obj->getRotate().y), false);
}

}  // namespace uking::action
