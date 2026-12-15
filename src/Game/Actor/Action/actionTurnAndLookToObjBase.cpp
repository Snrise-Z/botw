#include "Game/Actor/Action/actionTurnAndLookToObjBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

// NON_MATCHING: instruction scheduling differs (the compiler interleaves the field loads and
// stores in a different order); every field is initialized to the same value as the original's
// constructor. Codegen only.
TurnAndLookToObjBase::TurnAndLookToObjBase(const InitArg& arg) : PlayerAction(arg) {}

TurnAndLookToObjBase::~TurnAndLookToObjBase() = default;

bool TurnAndLookToObjBase::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void TurnAndLookToObjBase::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void TurnAndLookToObjBase::leave_() {}

void TurnAndLookToObjBase::loadParams_() {
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mFaceId_d, "FaceId");
    getDynamicParam(&mTurnDirection_d, "TurnDirection");
    getDynamicParam(&mIsValid_d, "IsValid");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mPosOffset_d, "PosOffset");
    getDynamicParam(&mTurnPosition_d, "TurnPosition");
}

void TurnAndLookToObjBase::calc_() {}

// NON_MATCHING: the zero-vector stores and the mFaceId store are scheduled differently, and the
// compiler copies the zero vectors component by component instead of as an 8-byte load followed
// by a 4-byte one. The stored values are identical. Codegen only.
void TurnAndLookToObjBase::initLookAtParams() {
    mObjectId = *mObjectId_d;
    mFaceId = *mFaceId_d;
    mTargetDir = sead::Vector3f::zero;
    mPosOffsetRotated = sead::Vector3f::zero;
    mUsePreviousPos = false;
    mIsValid = *mIsValid_d;
    mActorName = mActorName_d;
    mUniqueName = mUniqueName_d;
}

// NON_MATCHING: the target position is copied component by component instead of with a wide
// load/store pair, which also makes the body slightly larger. Codegen only.
bool TurnAndLookToObjBase::findLinkedLookAtTarget(ksys::act::BaseProcLink* link,
                                                  sead::Vector3f* pos,
                                                  const sead::SafeString& actor_name) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::findLinkedActor(&accessor, getActor(), actor_name);
    auto* obj = ksys::act::findLinkReferenceObj(getActor(), actor_name, "", nullptr);

    if (accessor.hasProc()) {
        accessor.linkAcquire(link);
    } else {
        if (!obj)
            return false;
        *pos = obj->getTranslate();
    }

    return true;
}

// NON_MATCHING: register allocation and instruction scheduling differ throughout (the RTTI
// interface pointer is reloaded per iteration instead of being kept in a callee-saved register,
// and the match flag lives on the stack). The evaluated expressions and control flow are the
// same. Codegen only.
bool TurnAndLookToObjBase::findLookAtTarget(ksys::act::BaseProcLink* link, sead::Vector3f* pos,
                                            const sead::SafeString& actor_name,
                                            const sead::SafeString& unique_name) {
    if (!ksys::gdt::Manager::instance()) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return false;
    }

    auto* mgr = ksys::act::BaseProcMgr::instance();
    sead::CriticalSection* cs = mgr->lockProcMap();
    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                         ksys::act::BaseProcMgr::ProcFilter::Initializing |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;

    bool found = false;
    for (auto* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = mgr->getNextProc(cs, proc, filters)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (actor_name != proc->getName())
            continue;

        if (!proc->isCalc())
            continue;

        if (!unique_name.isEmpty() || actor->getUniqueName()) {
            if (!actor->getUniqueName())
                continue;
            if (unique_name != sead::SafeString(actor->getUniqueName()))
                continue;
        }

        link->acquire(proc, false);
        found = true;
    }
    mgr->unlockProcMap();

    if (found)
        return true;

    ksys::map::Object* obj;
    if (unique_name.isEmpty())
        obj = ksys::act::findLinkReferenceObj(getActor(), actor_name, "", nullptr);
    else
        obj = ksys::act::findLinkReferenceObj(getActor(), actor_name, unique_name, nullptr);
    if (!obj)
        return false;

    *pos = obj->getTranslate();
    return true;
}

// NON_MATCHING: register allocation and instruction scheduling differ throughout, so most of the
// floating-point work lands in different registers. Every case evaluates the same expressions and
// the control flow is the same as the original's. Codegen only.
void TurnAndLookToObjBase::calcLookAtTargetDir(ksys::act::BaseProcLink* link,
                                               const sead::Vector3f* dir) {
    switch (mObjectId) {
    case -1: {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);

        mTargetDir = accessor.getActorMtx().getTranslation();
        mTargetDir -= getActor()->getMtx().getTranslation();

        sead::Quatf q;
        q.makeVectorRotation(sead::Vector3f::ez, accessor.getActorMtx().getBase(2));
        sead::Matrix34f m;
        m.fromQuat(q);
        sead::Vector3f offset;
        offset.setRotated(m, *mPosOffset_d);
        mPosOffsetRotated = offset;
        mTargetDir += offset;

        if (mFaceId == 2)
            applyLookAt(nullptr, &sead::Vector3f::zero);
        break;
    }
    case 0:
    case 4: {
        if (link == nullptr) {
            mTargetDir = *dir - getActor()->getMtx().getTranslation();
            if (mFaceId == 2)
                applyLookAt(nullptr, dir);
            break;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);

        sead::Vector3f target_pos;
        if (mUsePreviousPos)
            target_pos = ksys::act::acc::getPreviousPos2(accessor);
        else
            target_pos = accessor.getActorMtx().getTranslation();

        mTargetDir = target_pos;
        mTargetDir -= getActor()->getMtx().getTranslation();

        sead::Quatf q;
        q.makeVectorRotation(sead::Vector3f::ez, accessor.getActorMtx().getBase(2));
        sead::Matrix34f m;
        m.fromQuat(q);
        sead::Vector3f offset;
        offset.setRotated(m, *mPosOffset_d);
        mPosOffsetRotated = offset;
        mTargetDir += offset;

        if (mFaceId == 2)
            applyLookAt(link, &sead::Vector3f::zero);
        break;
    }
    case 1: {
        mTargetDir = *getTurnTargetPos() - getActor()->getMtx().getTranslation();
        if (mFaceId == 2)
            applyLookAt(nullptr, getTurnTargetPos());
        break;
    }
    case 2: {
        sead::Matrix34f m;
        m.makeR(sead::Vector3f(0.0f, sead::Mathf::deg2rad(*mTurnDirection_d), 0.0f));
        mTargetDir.setRotated(m, sead::Vector3f::ez);

        sead::Vector3f local;
        local.setRotated(m, mLookAtPos);
        if (mFaceId == 2)
            applyLookAt(nullptr, &local);
        break;
    }
    case 3: {
        auto* target_link =
            ksys::evt::Manager::instance()->getBaseProcLinkForActorOrActiveLink(nullptr);
        if (target_link == nullptr) {
            setFailed();
            return;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(target_link, &accessor);

        mTargetDir = accessor.getActorMtx().getTranslation();
        mTargetDir -= getActor()->getMtx().getTranslation();

        sead::Quatf q;
        q.makeVectorRotation(sead::Vector3f::ez, accessor.getActorMtx().getBase(2));
        sead::Matrix34f m;
        m.fromQuat(q);
        sead::Vector3f offset = m * *mPosOffset_d;
        mPosOffsetRotated = offset;
        mTargetDir += offset;

        if (mFaceId == 2)
            applyLookAt(target_link, &sead::Vector3f::zero);
        break;
    }
    case 5:
        if (mFaceId == 2)
            applyLookAtToLinkedProc();
        break;
    }
}

void TurnAndLookToObjBase::applyLookAt(ksys::act::BaseProcLink* link, const sead::Vector3f* pos) {}

void TurnAndLookToObjBase::applyLookAtToLinkedProc() {}

sead::Vector3f* TurnAndLookToObjBase::getTurnTargetPos() {
    return mTurnPosition_d;
}

}  // namespace uking::action
