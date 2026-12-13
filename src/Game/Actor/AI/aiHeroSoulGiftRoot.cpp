#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
// Sent to the root once the hero's soul has been received; makes it leave.
constexpr u32 cChangeToExitMessageType = 0x08000036;
}  // namespace

HeroSoulGiftRoot::HeroSoulGiftRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HeroSoulGiftRoot::~HeroSoulGiftRoot() = default;

bool HeroSoulGiftRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mShouldChangeToExit = false;
    mInitMtx = getActor()->getMtx();
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().set(1);

    sead::Matrix34f mtx;
    if (calcMtx(&mtx))
        getActor()->setMtx(mtx, false, true);

    if (canActivate())
        changeChild("発動");
    else
        changeChild("待機");
}

void HeroSoulGiftRoot::calc_() {
    {
        sead::Matrix34f mtx;
        if (calcMtx(&mtx))
            getActor()->setMtx(mtx, false, true);
    }

    if (mShouldChangeToExit) {
        changeToExit();
        return;
    }

    auto* child = getCurrentChild();
    if (isCurrentChild("待機") && canActivate()) {
        changeChild("発動");
        return;
    }

    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("発動")) {
        sleepOrChangeToExit();
        return;
    }

    if (isCurrentChild("退場"))
        setFinished();
}

void HeroSoulGiftRoot::sleepOrChangeToExit() {
    if (getActor()->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Invisible))
        getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    else
        changeChild("退場");
}

void HeroSoulGiftRoot::leave_() {
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().reset(1);
}

void HeroSoulGiftRoot::loadParams_() {
    getStaticParam(&mUseInitMtxForBasePos_s, "UseInitMtxForBasePos");
    getStaticParam(&mUseInitMtxForBaseRot_s, "UseInitMtxForBaseRot");
    getStaticParam(&mPosOffset_s, "PosOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
}

void HeroSoulGiftRoot::storePlayerMtx() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (accessor.hasProc())
        mInitMtx = accessor.getActorMtx();
}

bool HeroSoulGiftRoot::calcBaseMtx(sead::Matrix34f* mtx) {
    if (*mUseInitMtxForBasePos_s && *mUseInitMtxForBaseRot_s) {
        *mtx = mInitMtx;
        return true;
    }

    if (getActor()->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::PlayerControl)) {
        *mtx = sead::Matrix34f::ident;
        return true;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    if (*mUseInitMtxForBasePos_s) {
        sead::Vector3f t = mInitMtx.getTranslation();
        *mtx = accessor.getActorMtx();
        mtx->setTranslation(t);
    } else {
        const bool use_rot = *mUseInitMtxForBaseRot_s;
        const sead::Matrix34f& actor_mtx = accessor.getActorMtx();
        if (use_rot) {
            const sead::Vector3f t = actor_mtx.getTranslation();
            *mtx = mInitMtx;
            mtx->setTranslation(t);
        } else {
            *mtx = actor_mtx;
        }
    }
    return true;
}

// NON_MATCHING: codegen only; the translation offset is computed after the rotation here, so the
// instruction scheduling and register allocation differ slightly (the instruction count is the
// same, no logic is missing).
bool HeroSoulGiftRoot::calcMtx(sead::Matrix34f* mtx) {
    sead::Matrix34f base;
    if (!calcBaseMtx(&base))
        return false;

    sead::Matrix33f rot;
    rot.makeR(*mRotOffset_s);

    sead::Matrix33f lin;
    lin.setMul(base, rot);

    sead::Vector3f trans;
    trans.setMul(base, *mPosOffset_s);

    *mtx = sead::Matrix34f(lin, trans);
    return true;
}

void HeroSoulGiftRoot::changeToExit() {
    mShouldChangeToExit = false;
    if (!isCurrentChild("退場"))
        sleepOrChangeToExit();
}

bool HeroSoulGiftRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cChangeToExitMessageType)
        return false;

    mShouldChangeToExit = true;
    return true;
}

bool HeroSoulGiftRoot::canActivate() {
    return true;
}

}  // namespace uking::ai
