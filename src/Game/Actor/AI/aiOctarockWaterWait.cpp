#include "Game/Actor/AI/aiOctarockWaterWait.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"
#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetNotSpAttackingFilter.h"
#include "Game/Actor/AI/aiIsEnemySearchTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actOctarockFormChangeUnit.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::ai {

static bool isRaining() {
    auto* world = ksys::world::Manager::instance();
    return world && world->getWeatherMgr()->isRaining();
}

inline void OctarockWaterWait::RandomDelay::init(s32 min, s32 max) {
    min_frames = sead::Mathi::min(min, max);
    max_frames = sead::Mathi::max(min, max);
    reset();
}

inline void OctarockWaterWait::RandomDelay::reset() {
    remaining = min_frames == max_frames ?
                    min_frames :
                    sead::GlobalRandom::instance()->getS32Range(min_frames, max_frames);
}

inline void OctarockWaterWait::RandomDelay::update(bool count_down) {
    if (count_down)
        ksys::Timer::update(&remaining, -1.0f);
    else
        reset();
}

OctarockWaterWait::OctarockWaterWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OctarockWaterWait::~OctarockWaterWait() = default;

bool OctarockWaterWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline act::OctarockFormChangeUnit* OctarockWaterWait::getFormChangeUnit() const {
    auto* base = *static_cast<AITreeVariableBase**>(mOctarockFormChangeUnit_a);
    return sead::DynamicCast<act::OctarockFormChangeUnit>(base);
}

void OctarockWaterWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitTime = 0.0f;
    mRiseDelay.init(*mRiseDelayTimeMin_s, *mRiseDelayTimeMax_s);
    mFinishFloatDelay.init(*mFinishFloatDelayTimeMin_s, *mFinishFloatDelayTimeMax_s);
    mBaseHeight = -1.0f;
    if (mActor->getRootAi()->getI() != 5 && isRaining()) {
        changeToRise();
    } else {
        mWaitTime = 0.0f;
        changeChild("待機");
    }
}

// NON_MATCHING: Rain and idle paths duplicate the finish-delay reset. The wait timer and
// parameter packs use cached addresses, and both sound transitions share a position slot.
void OctarockWaterWait::calc_() {
    const bool raining = isRaining();
    const bool too_early = mWaitTime < *mNoRiseTime_s;
    mRiseDelay.update(!too_early && isCurrentChild("待機") && raining);
    mFinishFloatDelay.update(!raining && !isCurrentChild("待機"));

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("浮上")) {
            sead::Vector3f pos;
            if (auto* source = findSightTarget())
                changeToNoticePlayer(source);
            else if (findAwarenessSourcePos(&pos))
                changeToNoticeSoundChild(pos);
            else
                changeToFloatChild();
            return;
        }
        if (isCurrentChild("浮遊")) {
            changeToFinishFloat();
            return;
        }
        if (isCurrentChild("プレイヤー気づき")) {
            changeToFall();
            return;
        }
        if (isCurrentChild("音気づき")) {
            changeToFloatChild();
            return;
        }
        if (isCurrentChild("カツラ反応")) {
            changeToFall();
            return;
        }
        if (isCurrentChild("浮遊終了")) {
            changeToFall();
        } else {
            mWaitTime = 0.0f;
            changeChild("待機");
            return;
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("待機")) {
            if (mRiseDelay.remaining <= 0.0f && raining) {
                changeToRise();
                return;
            }
        } else if (isCurrentChild("浮遊") || isCurrentChild("浮上")) {
            if (auto* source = findSightTarget()) {
                changeToNoticePlayer(source);
                return;
            }
            sead::Vector3f pos;
            if (findAwarenessSourcePos(&pos)) {
                changeToNoticeSoundChild(pos);
                return;
            }
            if (selectTargetPos(&pos)) {
                changeToWigReaction(pos);
                return;
            }
            if (!raining && mFinishFloatDelay.remaining <= 0.0f) {
                changeToFinishFloat();
                return;
            }
        } else if (isCurrentChild("音気づき")) {
            if (auto* source = findSightTarget()) {
                changeToNoticePlayer(source);
                return;
            }
            sead::Vector3f pos;
            if (selectTargetPos(&pos)) {
                changeToWigReaction(pos);
                return;
            }
            if (!raining && mFinishFloatDelay.remaining <= 0.0f) {
                changeToFinishFloat();
                return;
            }
        }
    }

    if (isCurrentChild("待機")) {
        if (mWaitTime < *mNoRiseTime_s)
            ksys::Timer::update(&mWaitTime, 1.0f);
    } else if (isCurrentChild("浮遊") || isCurrentChild("音気づき")) {
        if (!mActor->getInWater())
            return;
        const f32 y = mActor->getMtx().getTranslation().y;
        const f32 depth = mActor->getWaterSurfaceY() - y;
        if (depth > 0.0f) {
            const f32 height = depth + y + *mMinHeightFromWater_s;
            if (height > mBaseHeight) {
                mBaseHeight = height;
                getCurrentChild()->setDynamicParam(mBaseHeight, "BaseHeight");
            }
        }
    }
}

inline ksys::act::AwarenessSource* OctarockWaterWait::findSightTarget() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return nullptr;
    IsEnemyRaceSearchTargetFilter filter(mActor);
    auto* sight = awareness->getSensor(0);
    return sight ? sight->getSourcePool().getNextSource(&filter) : nullptr;
}

// NON_MATCHING: The two filters share a cleanup tail with extra branches for the optional output.
bool OctarockWaterWait::findAwarenessSourcePos(sead::Vector3f* out) const {
    auto* actor = mActor;
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return false;

    IsEnemySearchTargetFilter sound_filter(actor);
    if (auto* hearing = awareness->getSensor(1)) {
        if (auto* source = hearing->getSourcePool().getNextSource(&sound_filter)) {
            if (out)
                *out = source->getLastPos();
            return true;
        }
    }

    IsEnemyRaceSearchTargetNotSpAttackingFilter worry_filter(actor);
    auto* worry = awareness->getSensor(3);
    if (!worry)
        return false;
    auto* source = worry->getSourcePool().getNextSource(&worry_filter);
    if (!source)
        return false;
    if (out)
        *out = source->getLastPos();
    return true;
}

inline void OctarockWaterWait::changeToRise() {
    if (auto* unit = getFormChangeUnit())
        act::setOctarockSurfacedStateMaybe(unit);
    changeChild("浮上");
}

inline void OctarockWaterWait::changeToFall() {
    if (auto* unit = getFormChangeUnit())
        act::aiOctarockShow(unit);
    mActor->requestNoticeUIState(0, 0.0f);
    changeChild("落下");
}

inline void OctarockWaterWait::changeToFinishFloat() {
    mActor->requestNoticeUIState(0, 0.0f);
    changeChild("浮遊終了");
}

inline void OctarockWaterWait::changeToNoticePlayer(ksys::act::AwarenessSource* source) {
    setEnemyTarget(mActor, &source->getTargetLink(), &source->getMtx(), nullptr);
    mActor->requestNoticeUIState(4, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(source->getLastPos(), "TargetPos", -1);
    changeChild("プレイヤー気づき", &pack);
}

void OctarockWaterWait::changeToNoticeSoundChild(const sead::Vector3f& pos) {
    if (mBaseHeight < 0.0f)
        mBaseHeight = mActor->getMtx().getTranslation().y;
    mActor->requestNoticeUIState(2, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    pack.addFloat(mBaseHeight, "BaseHeight", -1);
    changeChild("音気づき", &pack);
}

void OctarockWaterWait::changeToFloatChild() {
    if (mBaseHeight < 0.0f)
        mBaseHeight = mActor->getMtx().getTranslation().y;
    mActor->requestNoticeUIState(0, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addFloat(mBaseHeight, "BaseHeight", -1);
    changeChild("浮遊", &pack);
}

inline void OctarockWaterWait::changeToWigReaction(const sead::Vector3f& pos) {
    mActor->requestNoticeUIState(0, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("カツラ反応", &pack);
}

bool OctarockWaterWait::selectTargetPos(sead::Vector3f* out) const {
    auto* wig = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild());
    if (wig) {
        if (!act::hasSensorAttackInfo(wig))
            return false;
        if (out)
            *out = act::getPlayerPosition();
    } else if (out) {
        out->setMul(mActor->getMtx(), sead::Vector3f::ez);
    }
    return true;
}

void OctarockWaterWait::leave_() {
    if (auto* unit = getFormChangeUnit())
        act::aiOctarockShow(unit);
    mActor->requestNoticeUIState(0, 0.0f);
}

bool OctarockWaterWait::isChangeable() const {
    return isCurrentChild("待機") && getCurrentChild()->isChangeable();
}

void OctarockWaterWait::loadParams_() {
    getStaticParam(&mNoRiseTime_s, "NoRiseTime");
    getStaticParam(&mRiseDelayTimeMin_s, "RiseDelayTimeMin");
    getStaticParam(&mRiseDelayTimeMax_s, "RiseDelayTimeMax");
    getStaticParam(&mFinishFloatDelayTimeMin_s, "FinishFloatDelayTimeMin");
    getStaticParam(&mFinishFloatDelayTimeMax_s, "FinishFloatDelayTimeMax");
    getStaticParam(&mMinHeightFromWater_s, "MinHeightFromWater");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

}  // namespace uking::ai
