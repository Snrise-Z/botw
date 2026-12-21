#include "Game/Actor/Action/actionGanonThrowMultiTornado.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

GanonThrowMultiTornado::GanonThrowMultiTornado(const InitArg& arg) : GanonThrowTornado(arg) {}

GanonThrowMultiTornado::~GanonThrowMultiTornado() = default;

bool GanonThrowMultiTornado::init_(sead::Heap* heap) {
    return GanonThrowTornado::init_(heap);
}

void GanonThrowMultiTornado::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonThrowTornado::enter_(params);
}

void GanonThrowMultiTornado::leave_() {
    GanonThrowTornado::leave_();
}

void GanonThrowMultiTornado::loadParams_() {
    GanonThrowTornado::loadParams_();
    getStaticParam(&mAppearOffset1_s, "AppearOffset1");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
}

void GanonThrowMultiTornado::calc_() {
    GanonThrowTornado::calc_();
}

// NON_MATCHING: codegen only. Like the base class's method, the original tail-calls the base
// getTornadoPartsActor and getActorPartsActor from their branches, whereas this build routes those
// return paths through a shared epilogue. The calls, branches and values are identical.
ksys::act::BaseProcLink& GanonThrowMultiTornado::getTornadoPartsActor(s32 index) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return uking::ai::sEmptyTargetLink;

    if (index == 0)
        return GanonThrowTornado::getTornadoPartsActor(index);

    return ksys::act::getActorPartsActor(enemy->getPartsActorList(), mThrowPartsName1_d);
}

const sead::Vector3f* GanonThrowMultiTornado::getTornadoSpawnOffset(s32 index) const {
    if (index == 0)
        return GanonThrowTornado::getTornadoSpawnOffset(index);

    return mAppearOffset1_s;
}

}  // namespace uking::action
