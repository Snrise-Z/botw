#include "Game/Actor/Action/actionCreateActorInAreaBasic.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Scene/Resetter.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::action {

CreateActorInAreaBasic::CreateActorInAreaBasic(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: only the scheduling of the three handle destructor calls and of the vtable
// stores differs.
CreateActorInAreaBasic::~CreateActorInAreaBasic() = default;

bool CreateActorInAreaBasic::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CreateActorInAreaBasic::enter_(ksys::act::ai::InlineParamPack* params) {
    mIntervalTimer.reset(*mCreateNewActorIntervalFirst_s);
    mContinueTimer.reset(*mCreateContinueTime_s);
    mAfterWaitTimer.reset(*mAfterWaitTime_s);

    auto* actor = mActor;
    mHandle1.deleteProc();
    mHandle2.deleteProc();
    mHandle3.deleteProc();

    mCreateCount = 0;
    const f32 create_count = *mCreateBasePosNum_s + 1;
    mCreateInterval = (*mCreateContinueTime_s + 2.0f) / create_count;
    mCreateTimer.reset(mCreateInterval);

    if (auto* area_management = actor->getField598()) {
        auto* flags = reinterpret_cast<u32*>(static_cast<u8*>(area_management) + 0x10);
        *flags |= 0x40;
    }
}

void CreateActorInAreaBasic::leave_() {
    auto* actor = mActor;
    mHandle1.deleteProc();
    mHandle2.deleteProc();
    mHandle3.deleteProc();

    if (auto* area_management = actor->getField598()) {
        auto* flags = reinterpret_cast<u32*>(static_cast<u8*>(area_management) + 0x10);
        *flags &= ~0x40;
    }
}

void CreateActorInAreaBasic::loadParams_() {
    getStaticParam(&mCreateBasePosNum_s, "CreateBasePosNum");
    getStaticParam(&mCreateNewActorIntervalFirst_s, "CreateNewActorIntervalFirst");
    getStaticParam(&mCreateNewActorInterval_s, "CreateNewActorInterval");
    getStaticParam(&mCreateContinueTime_s, "CreateContinueTime");
    getStaticParam(&mAfterWaitTime_s, "AfterWaitTime");
    getStaticParam(&mIsAllowCreateNoSafeArea_s, "IsAllowCreateNoSafeArea");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mBaseOffset_s, "BaseOffset");
    getStaticParam(&mCreateRandArea_s, "CreateRandArea");
    getStaticParam(&mProhibitedCreateArea_s, "ProhibitedCreateArea");
}

void CreateActorInAreaBasic::calc_() {
    mIntervalTimer.update();
    mContinueTimer.update();
    mCreateTimer.update();

    if (isCreateFinished())
        setFinished();
    else
        updateCreateActor();
}

// NON_MATCHING: the random-position loop is compiled as a countdown loop, and the
// prohibited-area test is evaluated with chained conditional compares instead of one
// combined boolean; the operations and results are otherwise identical.
void CreateActorInAreaBasic::updateCreateActor() {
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

                    sead::Vector3f pos;
                    getCreateBasePos(&pos);
                    pos += *mBaseOffset_s + random;

                    ksys::act::BaseProcHandle* handle = nullptr;
                    if (!mHandle1.isAllocatedOrFailed())
                        handle = &mHandle1;
                    else if (!mHandle2.isAllocatedOrFailed())
                        handle = &mHandle2;
                    else if (!mHandle3.isAllocatedOrFailed())
                        handle = &mHandle3;

                    if (handle) {
                        ksys::act::InstParamPack pack;
                        pack->addPosition(pos);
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
        }

        mIntervalTimer.reset(*mCreateNewActorInterval_s);
    }

    if (mHandle1.isProcReady()) {
        mHandle1.releaseAndWakeProc();
    } else if (mHandle1.hasProcCreationFailed()) {
        mHandle1.deleteProcIfFailed();
    }

    if (mHandle2.isProcReady()) {
        mHandle2.releaseAndWakeProc();
    } else if (mHandle2.hasProcCreationFailed()) {
        mHandle2.deleteProcIfFailed();
    }

    if (mHandle3.isProcReady()) {
        mHandle3.releaseAndWakeProc();
    } else if (mHandle3.hasProcCreationFailed()) {
        mHandle3.deleteProcIfFailed();
    }
}

// NON_MATCHING: the vector copy is split into three separate component copies instead of a
// component pair followed by a component.
void CreateActorInAreaBasic::getCreateBasePos(sead::Vector3f* pos) {
    *pos = uking::act::getPlayerPosition();
}

bool CreateActorInAreaBasic::isCreateFinished() {
    if (mContinueTimer.value <= sead::Mathf::epsilon()) {
        mAfterWaitTimer.update();
        if (mAfterWaitTimer.value <= sead::Mathf::epsilon())
            return true;
    }

    return false;
}

}  // namespace uking::action
