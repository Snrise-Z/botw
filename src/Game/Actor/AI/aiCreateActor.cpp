#include "Game/Actor/AI/aiCreateActor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::ai {

CreateActor::CreateActor(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CreateActor::~CreateActor() = default;

bool CreateActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CreateActor::enter_(ksys::act::ai::InlineParamPack* params) {
    requestCreateActorAndChangeChild(nullptr);
}

void CreateActor::leave_() {
    if (mHandle.isAllocatedOrFailed())
        mHandle.deleteProc();
}

void CreateActor::calc_() {
    if (isCurrentChild("生成中")) {
        if (!mHandle.isAllocatedOrFailed())
            return;

        if (mHandle.isProcReady()) {
            auto* child = getCurrentChild();
            if (child->isChangeable() || child->isFinished() || child->isFailed()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addPointer(&mHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
                changeChild("生成", &pack);
            }
        } else if (mHandle.hasProcCreationFailed()) {
            mHandle.deleteProcIfFailed();
            setFailed();
        }
    } else if (isCurrentChild("生成")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
    }
}

void CreateActor::requestCreateActorAndChangeChild(ksys::act::ai::InlineParamPack* params) {
    if (mHandle.isAllocatedOrFailed())
        mHandle.deleteProc();

    ksys::act::InstParamPack pack;
    pack->addMatrix(getActor()->getMtx());
    ksys::act::ActorCreator::addScale(pack, *mScale_s);

    if (*mCreatePriorityState_s == 2)
        ksys::act::ActorCreator::setCreatePriorityState2(pack, getActor());
    else if (*mCreatePriorityState_s == 1)
        ksys::act::ActorCreator::setCreatePriorityState1(pack, getActor());

    ksys::act::ActorCreator::instance()->requestCreateActor(
        getActorName()->cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle,
        &pack, nullptr, 1);

    changeChild("生成中", params);
}

void CreateActor::loadParams_() {
    getStaticParam(&mCreatePriorityState_s, "CreatePriorityState");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorName_s, "ActorName");
}

sead::SafeString* CreateActor::getActorName() {
    return &mActorName_s;
}

}  // namespace uking::ai
