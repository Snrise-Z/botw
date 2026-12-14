#include "Game/Actor/AI/aiAddDemoCall.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::ai {

AddDemoCall::AddDemoCall(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mSender(&getActor()->getMessageTransceiver()) {}

AddDemoCall::~AddDemoCall() = default;

bool AddDemoCall::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler converts the event result to a boolean at a different point
// relative to the metadata destructor; the calls and the control flow are identical.
void AddDemoCall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!*mOnlyOne_s) {
        bool called;
        {
            ksys::evt::Metadata metadata(mDemoName_s.cstr(), mEntryPoint_s.cstr());
            ksys::evt::CallArg arg;
            arg.mUserData = nullptr;
            arg.mActor = getActor();
            arg.mMetadata = &metadata;
            called = ksys::evt::Manager::instance()->callEvent(&arg);
        }
        mIsEventCalled = called;
    } else {
        ksys::act::Actor* actor = getActor();
        if (!sead::IsDerivedFrom<uking::act::Enemy>(actor)) {
            mIsEventCalled = true;
        } else {
            auto* enemy = static_cast<uking::act::Enemy*>(actor);
            if (!enemy->mInterestTargetFlags.isOnBit(9)) {
                enemy->mInterestTargetFlags.setBit(9);

                bool called;
                {
                    ksys::evt::Metadata metadata(mDemoName_s.cstr(), mEntryPoint_s.cstr());
                    ksys::evt::CallArg arg;
                    arg.mUserData = nullptr;
                    arg.mActor = getActor();
                    arg.mMetadata = &metadata;
                    called = ksys::evt::Manager::instance()->callEvent(&arg);
                }
                mIsEventCalled = called;

                if (*mIsBroadCastOnlyOne_s) {
                    mSender.mPayload.mLock.lock();
                    mSender.mPayload.mLink.acquire(getActor(), false);
                    mSender.mPayload.mLock.unlock();
                    sendMessageToRegistedBroadCastTag(getActor(), &mSender, nullptr);
                }

                mIsEventCalled = true;
            }
        }
    }

    changeChild("行動", params);
}

void AddDemoCall::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler converts the event result to a boolean at a different point
// relative to the metadata destructor; the logic is identical.
void AddDemoCall::calc_() {
    if (mIsEventCalled)
        return;

    bool called;
    {
        ksys::evt::Metadata metadata(mDemoName_s.cstr(), mEntryPoint_s.cstr());
        ksys::evt::CallArg arg;
        arg.mUserData = nullptr;
        arg.mActor = getActor();
        arg.mMetadata = &metadata;
        called = ksys::evt::Manager::instance()->callEvent(&arg);
    }
    mIsEventCalled = called;
}

bool AddDemoCall::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AddDemoCall::isFinished() const {
    return getCurrentChild()->isFinished();
}

void AddDemoCall::loadParams_() {
    getStaticParam(&mOnlyOne_s, "OnlyOne");
    getStaticParam(&mIsBroadCastOnlyOne_s, "IsBroadCastOnlyOne");
    getStaticParam(&mEntryPoint_s, "EntryPoint");
    getStaticParam(&mDemoName_s, "DemoName");
}

}  // namespace uking::ai
