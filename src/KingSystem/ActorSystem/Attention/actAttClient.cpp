#include "actAttClient.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorTemplate.h"

namespace ksys::act {

// NON_MATCHING: the member-init stores are scheduled in a different order and the float register
// allocation differs; the stored values and the logic are identical.
AttClient::AttClient() {
    if (auto* attention = Attention::instance()) {
        const f32 half = sead::Mathf::clampMin(attention->getDistanceWidth(), 0.0f) * 0.5f;
        const f32 lo = sead::Mathf::clampMin(attention->getDistanceCenter() - half, 0.0f);
        const f32 hi = sead::Mathf::clampMin(attention->getDistanceCenter() + half, 0.0f);
        if (lo != hi)
            mSearchDistance = sead::GlobalRandom::instance()->getF32Range(lo, hi);
        else
            mSearchDistance = lo;
    } else {
        mSearchDistance = 30.0f;
    }
}

AttClient::~AttClient() {
    mChecks.freeBuffer();
}

// NON_MATCHING: instruction scheduling and register allocation differ; the logic and the call
// sequence are identical.
bool AttClient::init(Actor* actor, res::AttClientList::Client* client, sead::Heap* heap) {
    mActor = actor;
    mClient = client;

    if (!actor || !client)
        return false;

    res::AttClient* att_client = client->client;
    if (!att_client)
        return false;

    const s32 num_checks = att_client->getNumChecks();
    if (num_checks > 0x20)
        return false;
    if (num_checks >= 1) {
        mChecks.tryAllocBuffer(num_checks, heap);
        if (!mChecks.getBufferPtr())
            return false;
    }

    if (mClient && mClient->client &&
        (mClient->client->getAttType() == AttType::Lock ||
         mClient->client->getAttType() == AttType::SwordSearch)) {
        sead::FixedSafeString<32> priority;
        att_client->appendPriority(&priority);
        if (priority != AttPriorityType::text(AttPriorityType::Default)) {
            const s32 num_priorities =
                ActorTemplate::instance()->getNumAttPriorityEntries(mActor->getProfile().cstr());
            sead::FormatFixedSafeString<512> msg(
                "【%s】(%s(%s))の優先度が【%s】です 設定を見直してください 【設定できる優先度：",
                mActor->getName().cstr(), getName().cstr(), mClient->client->getPath().cstr(),
                priority.cstr());
            if (num_priorities > 0) {
                const char* att_priority = nullptr;
                bool found = false;
                bool first = true;
                for (s32 i = 0; i < num_priorities; ++i) {
                    if (!ActorTemplate::instance()->getAttPriority(&att_priority,
                                                                   mActor->getProfile().cstr(), i))
                        continue;
                    if (priority == att_priority) {
                        found = true;
                        break;
                    }
                    if (!first)
                        msg.append(',');
                    msg.appendWithFormat("%s", att_priority);
                    first = false;
                }
                if (!found)
                    msg.append("】");
            }
        }
    }

    mEnabled = mClient->is_valid.ref();
    if (mClient && getName() == "SystemOn")
        mState = State::SystemControlled;

    mIsSpecialAction = false;
    const AttActionCode action = att_client->getActionCode();
    if (action == AttActionCode::Talk || action == AttActionCode::Sleep ||
        action == AttActionCode::Boot || action == AttActionCode::BootPStop ||
        action == AttActionCode::Remind || action == AttActionCode::KillTime)
        mIsSpecialAction = true;

    init_0();

    if (mClient && mClient->client &&
        (mClient->client->getAttType() == AttType::Lock ||
         mClient->client->getAttType() == AttType::SwordSearch)) {
        f32 base = 1.0f;
        if (mPriorityType == AttPriorityType::Bullet)
            base = 3.0f;
        else if (mPriorityType == AttPriorityType::Enemy)
            base = 2.0f;
        mRangeMin = base;
        mRangeMax = base + 1.0f;
    } else {
        setAttRange(&mRangeMin, &mRangeMax);
    }

    return true;
}

void AttClient::resetEnabled() {
    if (mClient)
        mEnabled = mClient->is_valid.ref();
}

void AttClient::enable() {
    mEnabled = true;
}

void AttClient::disable() {
    mEnabled = false;
}

void AttClient::setEnabled(bool enabled) {
    mEnabled = enabled;
}

bool AttClient::isEnabled() const {
    if (mState == State::ForceEnabled)
        return true;
    if (mState == State::Normal)
        return mEnabled;
    return false;
}

const sead::SafeString& AttClient::getName() const {
    return mClient->name.ref();
}

AttActionCode AttClient::getActionCode() const {
    return mClient->client->getActionCode();
}

void AttClient::setCallback(void* callback) {
    mCallback = callback;
}

}  // namespace ksys::act
