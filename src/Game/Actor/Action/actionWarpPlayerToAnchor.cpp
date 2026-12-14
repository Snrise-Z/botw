#include "Game/Actor/Action/actionWarpPlayerToAnchor.h"

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

WarpPlayerToAnchor::WarpPlayerToAnchor(const InitArg& arg) : DestPlayerWarpBase(arg) {}

// The explicit member destructor calls keep the generated destructor identical to the original;
// the SafeString destructors are trivial, so this is equivalent to the implicit calls.
WarpPlayerToAnchor::~WarpPlayerToAnchor() {
    mUniqueName_d.~SafeStringBase();
    mAnchorName_d.~SafeStringBase();
}

bool WarpPlayerToAnchor::init_(sead::Heap* heap) {
    return DestPlayerWarpBase::init_(heap);
}

void WarpPlayerToAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    DestPlayerWarpBase::enter_(params);
}

void WarpPlayerToAnchor::leave_() {
    DestPlayerWarpBase::leave_();
}

void WarpPlayerToAnchor::loadParams_() {
    DestPlayerWarpBase::loadParams_();
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

void WarpPlayerToAnchor::calc_() {
    DestPlayerWarpBase::calc_();
}

// NON_MATCHING: the compiler packs the warp position into a single stack slot instead of three
// separate slots, which changes the stack frame layout and the instruction scheduling of the
// rotation-scale matrix computation. Only codegen differs; the computed matrix is the same.
void WarpPlayerToAnchor::calcWarpDestMtx() {
    ksys::act::BaseProcLink* link = ksys::act::getBaseProcLinkForActorOrDummy(mActor);
    if (!link->hasProcInCalcState())
        return;

    ksys::map::Object* obj = ksys::act::findLinkReferenceObj(mActor, mAnchorName_d, mUniqueName_d);
    if (!obj) {
        sead::FixedSafeString<128> name;
        name.appendWithFormat("%s", mAnchorName_d.cstr());
        if (!mUniqueName_d.isEmpty())
            name.appendWithFormat("(ユニーク名：%s)", mUniqueName_d.cstr());
        SEAD_ASSERT_MSG(obj, "%s", name.cstr());

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        mWarpDestMtx = accessor.getActorMtx();
        return;
    }

    sead::Vector3f pos = obj->getTranslate();
    mWarpDestMtx.makeSRT(mPlayerScale, obj->getRotate(), pos);

    if (canUpdateSavePos(pos))
        setRestartPos(pos, obj->getRotate().y);
}

bool WarpPlayerToAnchor::isWarpDestValid() {
    return true;
}

}  // namespace uking::action
