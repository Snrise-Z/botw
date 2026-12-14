#include "Game/Actor/AI/aiInDemoSelect.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

namespace {
[[gnu::noinline]] bool isDemoEventActive(const sead::SafeString& file,
                                         const sead::SafeString& entry_point) {
    return ksys::evt::Manager::instance() &&
           ksys::evt::Manager::instance()->isActiveEventNameEqualTo(file, entry_point);
}
}  // namespace

InDemoSelect::InDemoSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InDemoSelect::~InDemoSelect() {
    // The SafeString members have virtual destructors, so destroy them explicitly.
    mDemoFile_s.~SafeStringBase();
    mDemoEntryPoint_s.~SafeStringBase();
}

bool InDemoSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InDemoSelect::resetTimer(s32 min, s32 max) {
    if (max != min)
        min += sead::GlobalRandom::instance()->getU32(max - min);

    mTimerStarted = false;
    mTimer = static_cast<f32>(min);
}

void InDemoSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isDemoEventActive(mDemoFile_s, mDemoEntryPoint_s)) {
        const s32 min = sead::Mathi::min(*mDemoRetDelayMax_s, 0);
        const s32 max = sead::Mathi::max(*mDemoRetDelayMax_s, 0);
        mRetDelayMin = min;
        mRetDelayMax = max;
        resetTimer(min, max);

        if (mActor->getAiInhibitor() ||
            (mActor->getMapObject() &&
             mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)))
            changeChild("デモ中", params);
        else if (*mOtherDemoNoRun_s)
            changeChild("非参加デモ", params);
        else
            changeChild("デモ終了", params);
    } else {
        changeChild("デモ終了", params);
    }
}

void InDemoSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InDemoSelect::loadParams_() {
    getStaticParam(&mDemoRetDelayMax_s, "DemoRetDelayMax");
    getStaticParam(&mOtherDemoNoRun_s, "OtherDemoNoRun");
    getStaticParam(&mForceChangeDemo_s, "ForceChangeDemo");
    getStaticParam(&mDemoFile_s, "DemoFile");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

void InDemoSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (!*mForceChangeDemo_s && !child->isChangeable())
        return;

    if (isCurrentChild("デモ中")) {
        if (isDemoEventActive(mDemoFile_s, mDemoEntryPoint_s)) {
            resetTimer(mRetDelayMin, mRetDelayMax);
            if (mActor->getAiInhibitor() ||
                (mActor->getMapObject() &&
                 mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)))
                return;
            if (*mOtherDemoNoRun_s)
                changeChild("非参加デモ");
            return;
        }
    } else if (isCurrentChild("非参加デモ")) {
        if (isDemoEventActive(mDemoFile_s, mDemoEntryPoint_s)) {
            resetTimer(mRetDelayMin, mRetDelayMax);
            if (mActor->getAiInhibitor() ||
                (mActor->getMapObject() &&
                 mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)))
                changeChild("デモ中");
            return;
        }
    } else {
        if (!isDemoEventActive(mDemoFile_s, mDemoEntryPoint_s))
            return;

        resetTimer(mRetDelayMin, mRetDelayMax);
        if (mActor->getAiInhibitor() ||
            (mActor->getMapObject() &&
             mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)))
            changeChild("デモ中");
        else if (*mOtherDemoNoRun_s)
            changeChild("非参加デモ");
        else
            changeChild("デモ中");
        return;
    }

    f32* timer = &mTimer;
    if (mTimerStarted)
        ksys::Timer::update(timer, -1.0f);
    else
        mTimerStarted = true;

    if (*timer < 0.0f)
        changeChild("デモ終了");
}

}  // namespace uking::ai
