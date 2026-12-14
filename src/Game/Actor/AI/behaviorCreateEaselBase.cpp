#include "Game/Actor/AI/behaviorCreateEaselBase.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::behavior {

CreateEaselBase::CreateEaselBase(const InitArg& arg) : Behavior(arg) {}

CreateEaselBase::~CreateEaselBase() = default;

bool CreateEaselBase::init_(sead::Heap* heap) {
    ksys::act::InstParamPack pack;

    const char* name = getActorName();
    if (name[0] != sead::SafeString::cNullChar)
        ksys::act::ActorCreator::instance()->requestCreateActor(
            name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle, &pack, nullptr,
            1);

    return true;
}

void CreateEaselBase::enter() {}

// NON_MATCHING: the compiler evaluates the terms of the matrix product and writes the constant
// components of the scale vector in a different order. The computed values are identical; only
// instruction scheduling and register allocation differ.
void CreateEaselBase::calc() {
    if (mActor->getConnectedCalcChild() != nullptr)
        return;

    if (!mHandle.isAllocatedOrFailed())
        return;

    if (mHandle.hasProcCreationFailed()) {
        mHandle.deleteProcIfFailed();

        ksys::act::InstParamPack pack;
        const char* name = getActorName();
        if (name[0] != sead::SafeString::cNullChar)
            ksys::act::ActorCreator::instance()->requestCreateActor(
                name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle, &pack,
                nullptr, 1);
    }

    if (!mHandle.isProcReady())
        return;

    if (!shouldWakeCreatedActor())
        return;

    auto* proc = mHandle.releaseAndWakeProc();
    if (sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
        auto* actor = static_cast<ksys::act::Actor*>(proc);

        sead::Vector3f scale(1.0f, 1.0f, 1.0f);
        sead::Vector3f pos = mActor->getMtx() * *mOffset_s;
        sead::Matrix34f mtx = mActor->getMtx();
        mtx.setTranslation(pos);

        actor->setMatrix(mtx, &scale);

        if (*mIsNoSystemDelete_s)
            actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);

        mActor->setConnectedCalcChild(actor, true);
    }

    ksys::act::InstParamPack pack;
    const char* name = getActorName();
    if (name[0] != sead::SafeString::cNullChar)
        ksys::act::ActorCreator::instance()->requestCreateActor(
            name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle, &pack, nullptr,
            1);
}

void CreateEaselBase::leave() {}

void CreateEaselBase::loadParams() {
    getBool(&mIsNoSystemDelete_s, "IsNoSystemDelete");
    getString(&mActorName_s, "ActorName");
    getVec3Static(&mOffset_s, "Offset");
}

const char* CreateEaselBase::getActorName() {
    return mActorName_s.cstr();
}

bool CreateEaselBase::shouldWakeCreatedActor() {
    return true;
}

}  // namespace uking::behavior
