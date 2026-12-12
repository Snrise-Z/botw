#include "Game/Actor/AI/aiLimitedTimeredActorCreator.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::ai {

LimitedTimeredActorCreator::LimitedTimeredActorCreator(const InitArg& arg)
    : Ai(arg), mTimer(mActor) {}

LimitedTimeredActorCreator::~LimitedTimeredActorCreator() {
    *static_cast<ActorLink**>(mGeneratedActorLink_a) = nullptr;
    mLinks.freeBuffer();
}

bool LimitedTimeredActorCreator::init_(sead::Heap* heap) {
    const s32 limit = *mCreateLimit_m;
    if (limit > 0)
        mLinks.tryAllocBuffer(limit, heap);

    mTimer.reset(1.0f, -1.0f);
    return true;
}

KSYS_ALWAYS_INLINE void LimitedTimeredActorCreator::resetCreateTimer() {
    f32 create_time = *mCreateTimer_s;
    if (*mCreateTimerRand_s > 0.0f)
        create_time += *mCreateTimerRand_s * sead::GlobalRandom::instance()->getF32();
    mTimer.reset(create_time, -1.0f);
}

void LimitedTimeredActorCreator::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mTimer.getValue() <= sead::Mathf::epsilon())
        resetCreateTimer();

    *static_cast<ActorLink**>(mGeneratedActorLink_a) = nullptr;
    createOneActor();
    changeChild("待機");
}

void LimitedTimeredActorCreator::leave_() {
    *static_cast<ActorLink**>(mGeneratedActorLink_a) = nullptr;
}

void LimitedTimeredActorCreator::loadParams_() {
    getStaticParam(&mCreateTimer_s, "CreateTimer");
    getStaticParam(&mCreateTimerRand_s, "CreateTimerRand");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mActorName_m, "ActorName");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

void LimitedTimeredActorCreator::createOneActor() {
    sead::SafeString actor_name;
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    const sead::SafeString& name = mActorName_m.isEmpty() ? mCreateActorName_s : mActorName_m;
    if (!ksys::eco::getEcosystemActorName(&actor_name, name, home_pos))
        return;

    s32 i = 0;
    const s32 num_links = mLinks.size();
    while (i < num_links && mLinks[i].hasProc())
        ++i;
    if (i >= num_links)
        return;

    if (mProcHandle.isAllocatedOrFailed()) {
        if (!mProcHandle.hasProcCreationFailed())
            return;
        mProcHandle.deleteProc();
    }

    ksys::act::InstParamPack pack;
    pack->addPosition(mActor->getMtx().getTranslation());
    ksys::act::ActorCreator::instance()->requestCreateActor(
        actor_name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mProcHandle,
        &pack, nullptr, 1);
}

void LimitedTimeredActorCreator::changeToCreate() {
    ActorLink* link = nullptr;
    s32 i = 0;
    const s32 num_links = mLinks.size();
    while (i < num_links && mLinks[i].hasProc())
        ++i;
    if (i < num_links)
        link = &mLinks[i];
    *static_cast<ActorLink**>(mGeneratedActorLink_a) = link;

    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(&mProcHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    changeChild("生成", &pack);
}

// NON_MATCHING: pure codegen difference. The guard around the timer update is encoded with a
// different floating-point condition code; the behaviour is identical except for NaN inputs.
void LimitedTimeredActorCreator::calc_() {
    if (mTimer.getValue() > sead::Mathf::epsilon())
        mTimer.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("生成"))
            return;

        if (mTimer.getValue() <= sead::Mathf::epsilon())
            resetCreateTimer();

        *static_cast<ActorLink**>(mGeneratedActorLink_a) = nullptr;
        createOneActor();
        changeChild("待機");
        return;
    }

    if (!child->isChangeable())
        return;

    if (!isCurrentChild("待機"))
        return;

    if (mProcHandle.isAllocatedOrFailed()) {
        if (mProcHandle.isProcReady()) {
            if (mTimer.getValue() <= sead::Mathf::epsilon())
                changeToCreate();
            return;
        }

        if (!mProcHandle.hasProcCreationFailed())
            return;

        mProcHandle.deleteProc();
    }

    createOneActor();
}

}  // namespace uking::ai
