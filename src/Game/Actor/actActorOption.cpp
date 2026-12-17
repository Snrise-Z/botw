#include "Game/Actor/actActorOption.h"

#include <new>

namespace uking::act {

ActorOption::~ActorOption() = default;

ActorOption* ActorOption::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) ActorOption(arg);
}

bool ActorOption::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    if (!DynamicActor::constructActorAtk(heap))
        return false;

    if (!DynamicActor::initContactCollector(heap))
        return false;

    if (getContactCollector() && mContactCollector && !mContactCollector->init(heap, nullptr)) {
        return false;
    }

    if (!createDamageMgr(heap))
        return false;

    mModelBindInfo = new (heap, 8) ksys::act::ModelBindInfo();
    if (!mModelBindInfo)
        return false;

    setModelBindInfo(mModelBindInfo);

    if (getDamageMgr())
        mAttackerInfo = new AttackerInfo();

    return true;
}

void ActorOption::preDelete2_(const PreDeleteArg& arg) {
    if (mAttackerInfo) {
        delete mAttackerInfo;
        mAttackerInfo = nullptr;
    }

    if (mModelBindInfo) {
        clearModelBindInfo(mModelBindInfo);
        delete mModelBindInfo;
        mModelBindInfo = nullptr;
    }

    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    destroyDamageMgr();
    DynamicActor::destroyActorAtk();
}

bool ActorOption::shouldUnload(u32* out_reason) {
    if (mParentLink.hasProc())
        return false;

    return shouldUnloadBecauseOfDistance(out_reason);
}

ksys::act::Actor* ActorOption::getAttachedActor() {
    return sead::DynamicCast<ksys::act::Actor>(mParentLink.getProc(nullptr, nullptr));
}

ksys::act::Actor* ActorOption::getAttackerActor() {
    return sead::DynamicCast<ksys::act::Actor>(mParentLink.getProc(nullptr, nullptr));
}

}  // namespace uking::act
