#include "Game/Actor/AI/aiCreateActorWithTarget.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Scene/Resetter.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::ai {

CreateActorWithTarget::CreateActorWithTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: identical destructor calls; only the compiler's register allocation for the
// vtable store differs.
CreateActorWithTarget::~CreateActorWithTarget() = default;

bool CreateActorWithTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: identical calls and stores; the compiler schedules the timer rate store before
// the timer value store.
void CreateActorWithTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mIntervalTimer.reset(30.0f);
    mContinueTimer.reset(*mCreateContinueTime_s);
    mAfterWaitTimer.reset(*mAfterWaitTime_s);

    mHandle1.deleteProc();
    mHandle2.deleteProc();
    mHandle3.deleteProc();

    mCreateCount = 0;
    const f32 create_interval = (*mCreateContinueTime_s + 2.0f) / (*mCreateBasePosNum_s + 1);
    mCreateInterval = create_interval;
    mCreateTimer.reset(create_interval);

    auto* area_management = mActor->getField598();
    auto* flags = reinterpret_cast<u32*>(static_cast<u8*>(area_management) + 0x10);
    *flags |= 0x40;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(getTargetPos(), "TargetPos", -1);
    changeChild("子ノード", &pack);
}

void CreateActorWithTarget::leave_() {
    mHandle1.deleteProc();
    mHandle2.deleteProc();
    mHandle3.deleteProc();

    auto* area_management = mActor->getField598();
    auto* flags = reinterpret_cast<u32*>(static_cast<u8*>(area_management) + 0x10);
    *flags &= ~0x40;
}

void CreateActorWithTarget::loadParams_() {
    getStaticParam(&mCreateNewActorInterval_s, "CreateNewActorInterval");
    getStaticParam(&mCreateBasePosNum_s, "CreateBasePosNum");
    getStaticParam(&mCreateContinueTime_s, "CreateContinueTime");
    getStaticParam(&mAfterWaitTime_s, "AfterWaitTime");
    getStaticParam(&mIsAllowCreateNoSafeArea_s, "IsAllowCreateNoSafeArea");
    getStaticParam(&mIsRotateTargetDir_s, "IsRotateTargetDir");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mBaseOffset_s, "BaseOffset");
    getStaticParam(&mCreateRandArea_s, "CreateRandArea");
    getStaticParam(&mProhibitedCreateArea_s, "ProhibitedCreateArea");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void CreateActorWithTarget::calc_() {
    mIntervalTimer.update();
    mContinueTimer.update();
    mCreateTimer.update();

    if (shouldFinish()) {
        setFinished();
        return;
    }

    updateCreateActor();

    getCurrentChild()->setDynamicParam(getTargetPos(), "TargetPos");
}

// NON_MATCHING: the random-position loop is compiled as a countdown loop, and the
// prohibited-area test is evaluated with chained conditional compares instead of one
// combined boolean; the operations and results are otherwise identical.
void CreateActorWithTarget::updateCreateActor() {
    if (mIntervalTimer.value <= sead::Mathf::epsilon()) {
        if (Resetter::instance()->finishedReset()) {
            if (mCreateTimer.value > sead::Mathf::epsilon() ||
                mCreateCount >= *mCreateBasePosNum_s) {
                const sead::Vector3f& rand_area = *mCreateRandArea_s;
                for (s32 i = 0; i < 7; ++i) {
                    sead::Vector3f random;
                    random.x =
                        sead::GlobalRandom::instance()->getF32Range(-rand_area.x, rand_area.x);
                    random.y =
                        sead::GlobalRandom::instance()->getF32Range(-rand_area.y, rand_area.y);
                    random.z =
                        sead::GlobalRandom::instance()->getF32Range(-rand_area.z, rand_area.z);

                    const sead::Vector3f& prohibited = *mProhibitedCreateArea_s;
                    const bool in_prohibited_area =
                        random.x >= -prohibited.x && random.x <= prohibited.x &&
                        random.y >= -prohibited.y && random.y <= prohibited.y &&
                        random.z >= -prohibited.z && random.z <= prohibited.z;
                    if (in_prohibited_area) {
                        if (i == 6) {
                            if (!*mIsAllowCreateNoSafeArea_s)
                                break;
                        } else {
                            continue;
                        }
                    }

                    const sead::Vector3f pos = getTargetPos() + *mBaseOffset_s + random;

                    ksys::act::BaseProcHandle* handle = nullptr;
                    if (!mHandle1.isAllocatedOrFailed())
                        handle = &mHandle1;
                    else if (!mHandle2.isAllocatedOrFailed())
                        handle = &mHandle2;
                    else if (!mHandle3.isAllocatedOrFailed())
                        handle = &mHandle3;

                    if (handle) {
                        ksys::act::InstParamPack pack;
                        addTargetPosCreateParams(&pack, pos);
                        ksys::act::ActorCreator::instance()->requestCreateActor(
                            mCreateActorName_s.cstr(),
                            ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), handle, &pack,
                            nullptr, 1);
                    }
                    break;
                }
            } else {
                ++mCreateCount;
                mCreateTimer.reset(mCreateInterval);
            }

            mIntervalTimer.reset(*mCreateNewActorInterval_s);
        }
    }

    if (mHandle1.isProcReady()) {
        onActorCreated(&mHandle1);
        mHandle1.releaseAndWakeProc();
    } else if (mHandle1.hasProcCreationFailed()) {
        mHandle1.deleteProcIfFailed();
    }

    if (mHandle2.isProcReady()) {
        onActorCreated(&mHandle2);
        mHandle2.releaseAndWakeProc();
    } else if (mHandle2.hasProcCreationFailed()) {
        mHandle2.deleteProcIfFailed();
    }

    if (mHandle3.isProcReady()) {
        onActorCreated(&mHandle3);
        mHandle3.releaseAndWakeProc();
    } else if (mHandle3.hasProcCreationFailed()) {
        mHandle3.deleteProcIfFailed();
    }
}

// NON_MATCHING: identical matrix and calls; only register allocation and instruction scheduling in
// the quaternion-to-matrix product differ (the degenerate case's sine constant is loaded from
// .rodata rather than materialised as an immediate).
void CreateActorWithTarget::addTargetPosCreateParams(ksys::act::InstParamPack* params,
                                                     const sead::Vector3f& pos) {
    if (!params)
        return;

    if (!*mIsRotateTargetDir_s) {
        params->getBuffer().addPosition(pos);
        return;
    }

    sead::Vector3f dir = getTargetPos() - pos;
    const f32 dist = dir.length();
    if (dist <= 0.0f) {
        params->getBuffer().addPosition(pos);
        return;
    }
    dir.multScalar(1.0f / dist);

    sead::Quatf q;
    sead::Matrix33f rot;
    if (q.makeVectorRotation(sead::Vector3f::ez, dir))
        rot.fromQuat(q);
    else
        rot.makeR(sead::Vector3f(0.0f, sead::Mathf::pi(), 0.0f));

    sead::Matrix34f mtx;
    mtx.makeT(pos);
    mtx.setMul(mtx, rot);
    params->getBuffer().addMatrix(mtx);
}

sead::Vector3f CreateActorWithTarget::getTargetPos() const {
    return *mTargetPos_d;
}

bool CreateActorWithTarget::shouldFinish() {
    if (mContinueTimer.value <= sead::Mathf::epsilon()) {
        mAfterWaitTimer.update();
        if (mAfterWaitTimer.value <= sead::Mathf::epsilon())
            return true;
    }

    return false;
}

void CreateActorWithTarget::onActorCreated(ksys::act::BaseProcHandle* handle) {}

}  // namespace uking::ai
