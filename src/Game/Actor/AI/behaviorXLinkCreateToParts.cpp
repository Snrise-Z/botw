#include "Game/Actor/AI/behaviorXLinkCreateToParts.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::behavior {

XLinkCreateToParts::XLinkCreateToParts(const InitArg& arg) : XLinkCreateBase(arg) {}

bool XLinkCreateToParts::init_(sead::Heap* heap) {
    return XLinkCreateBase::init_(heap);
}

void XLinkCreateToParts::enter() {
    XLinkCreateBase::enter();
}

void XLinkCreateToParts::calc() {
    XLinkCreateBase::calc();
}

void XLinkCreateToParts::leave() {
    XLinkCreateBase::leave();
}

void XLinkCreateToParts::loadParams() {
    XLinkCreateBase::loadParams();
    getString(&mPartsName, "PartsName");
    getVec3Static(&mOffset, "Offset");
}

void XLinkCreateToParts::getXLinkEndPos(sead::Vector3f* pos) {
    // The original leaves pos untouched unless the owner is an Enemy and the named part is in Calc.
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& parts_name = mPartsName;
    auto& parts = ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_name);
    if (!parts.hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&parts, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

void XLinkCreateToParts::getXLinkStartPos(sead::Vector3f* pos) {
    mActor->getMtx().getTranslation(*pos);
    sead::Vector3f offset = *mOffset;
    if (offset != sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        offset.rotate(mActor->getMtx());
        *pos += offset;
    }
}

}  // namespace uking::behavior
