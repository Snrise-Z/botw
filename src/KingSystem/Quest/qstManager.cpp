
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Quest/qstActorData.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::qst {

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

static sead::FixedSafeString<128> sQuestProductPath("Quest/QuestProduct.bquestpack");

Manager::~Manager() {
    cleanUp();
    util::safeDeleteHeap(mHeap);
}

void Manager::init(sead::Heap* heap) {
    if (sDisable)
        return;

    mHeap = util::DualHeap::tryCreate(0x99999, "QuestHeap", heap, util::getDebugHeap(), 8,
                                      sead::Heap::cHeapDirection_Forward, true);
    cleanUp();

    mStatusFlags = -0x51;
    mFlags = 0;
    mPrevState = mState;
    mState = 0;
    mStateTimer = 0;
}

void Manager::cleanUp() {
    mFrameCount = 0;
    mPhotoTargets.freeBuffer();
    mQuests.freeBuffer();
    mHandle.unloadAndResetUnitDeferredUnload();
}

bool Manager::isQuestActor(act::Actor* actor) const {
    for (int i = 0; i < mQuests.size(); ++i) {
        const auto* quest = mQuests[i];
        if (quest->isActorInCurrentStep(actor))
            return true;
    }
    return false;
}

void Manager::acquireIndicatorActor(act::Actor* actor) {
    if (actor == nullptr)
        return;

    // Debug leftovers?
    actor->getName().cstr();
    actor->getName().cstr();

    for (int i = 0; i < mQuests.size(); ++i) {
        Quest* quest = mQuests[i];
        if (quest == nullptr)
            continue;
        if (quest->mState != 2 && quest->isEnabled())
            quest->acquireIndicatorActor(actor);
    }
}

bool Manager::linkActor(act::Actor* actor) const {
    auto end = mQuests.end();
    for (auto it = mQuests.begin(); it != end; ++it) {
        if (it->mState != 2 && it->isEnabled() && !it->linkActor(actor))
            return false;
    }
    return true;
}

// NON_MATCHING: loops are nonmatching
bool Manager::buildPhotoTargets() {
    s32 size = mQuests.size();
    u32 data_count = 0;

    for (int i = 0; i < size; ++i) {
        data_count += mQuests[i]->mNumPhotoTargets;
    }

    if (data_count == 0)
        return true;
    if (!mPhotoTargets.tryAllocBuffer(data_count, mHeap, 8))
        return false;

    for (int i = 0; i < size; ++i) {
        s32 num2 = mQuests[i]->mNumPhotoTargets;
        for (int j = 0; j < num2; ++j) {
            CameraTarget* data = mQuests[i]->getPhotoTarget(j);
            if (data != nullptr) {
                mPhotoTargets.pushBack(data);
            }
        }
    }
    return true;
}

void Manager::finishQuests() {
    mFinishQuestsRequested = 1;
}

void Manager::resetAndLoadQuestInfo() {
    mFrameCount = 0;
    mPhotoTargets.freeBuffer();
    mQuests.freeBuffer();

    if (!mHandle.isSuccess()) {
        mHandle.unloadAndResetUnitDeferredUnload();

        res::LoadRequest req;
        req.mIsOnDemandLoad = true;
        req.mRequester = "qst::Manager";
        mHandle.requestLoad(sQuestProductPath, &req, nullptr);
        mFlags |= 2;
    }
}

void Manager::prepareFirstTimeGenStage() {
    // NON_MATCHING: only the store order differs: the original writes mFlags and the
    // mState/mStateTimer pair in the opposite order.
    mPrevState = mState;
    mState = 1;
    mStateTimer = 0;
    mFlags = 0;
}

bool Manager::rollbackQuestStep(const sead::SafeString& quest_name,
                                const sead::SafeString& step_name, bool setAocVersionFlag1) {
    return setQuestStep(quest_name, step_name, false, false, setAocVersionFlag1);
}

bool Manager::setQuestStepFromEvent(const sead::SafeString& quest_name,
                                    const sead::SafeString& step_name, bool force_run_telop,
                                    bool setAocVersionFlag1) {
    return setQuestStep(quest_name, step_name, true, force_run_telop, setAocVersionFlag1);
}

bool Manager::setQuestStep(const sead::SafeString& quest_name, const sead::SafeString& step_name,
                           bool copy_name, bool force_run_telop, bool setAocVersionFlag1) {
    u32 hash = sead::HashCRC32::calcStringHash(quest_name);
    for (auto it = mQuests.begin(), end = mQuests.end(); it != end; ++it) {
        if ((it->mState != 1 && it->mState != 2) || it->mNameHash != hash)
            continue;

        it->setStepChangePending();

        it->mRequestedStepName.copy(step_name);

        it->mAllowStepForward = false;
        it->mForceRunTelop = false;

        if (copy_name) {
            it->mAllowStepForward = true;
            if (step_name.isEmpty())
                it->mRequestedStepName.copy(it->getNextStepName());
        }
        if (force_run_telop)
            it->mForceRunTelop = true;
        if (setAocVersionFlag1)
            it->mAocVersionFlags |= 1;

        return true;
    }

    return false;
}

}  // namespace ksys::qst
