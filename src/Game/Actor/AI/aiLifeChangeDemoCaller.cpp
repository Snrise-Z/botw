#include "Game/Actor/AI/aiLifeChangeDemoCaller.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::ai {

LifeChangeDemoCaller::LifeChangeDemoCaller(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LifeChangeDemoCaller::~LifeChangeDemoCaller() = default;

bool LifeChangeDemoCaller::init_(sead::Heap* heap) {
    mIsDemoCalled = false;

    ksys::evt::Metadata metadata(mDemoName_s.cstr(), mDemoEntryPoint_s.cstr());
    metadata.setSkipIsStartableAirCheck(*mIsIgnorePlayerLand_s);
    mResidentEvent.initWithEvent_(mActor, &metadata);
    return true;
}

void LifeChangeDemoCaller::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mIsDemoCalled)
        mResidentEvent.loadEvent();

    s32 life = 1;
    if (auto* life_ptr = mActor->getLife())
        life = *life_ptr;
    mLastLife = life;

    changeChild("行動", params);
}

void LifeChangeDemoCaller::leave_() {
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mDisableDamageCalc = 0;

    if (mResidentEvent.isLoaded())
        mResidentEvent.unloadEvent();
}

void LifeChangeDemoCaller::calc_() {
    s32 life = 1;
    if (auto* life_ptr = mActor->getLife())
        life = *life_ptr;

    if (mIsDemoCalled)
        return;

    if (life == mLastLife)
        return;

    if (static_cast<f32>(life) < static_cast<f32>(mActor->getMaxLife()) * *mLifeRatio_s) {
        if (mResidentEvent.callEvent(false)) {
            mIsDemoCalled = true;
            mResidentEvent.unloadEvent();
        }

        if (auto* damage_mgr = mActor->getDamageMgr())
            damage_mgr->mDisableDamageCalc = 1;
    }
}

bool LifeChangeDemoCaller::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool LifeChangeDemoCaller::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool LifeChangeDemoCaller::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void LifeChangeDemoCaller::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mOnlyOnce_s, "OnlyOnce");
    getStaticParam(&mIsIgnorePlayerLand_s, "IsIgnorePlayerLand");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

}  // namespace uking::ai
