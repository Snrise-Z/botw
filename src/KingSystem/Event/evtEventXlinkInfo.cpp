#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::evt {

EventXlinkInfo::EventXlinkInfo() = default;

EventXlinkInfo::~EventXlinkInfo() {
    if (auto* proc = sead::DynamicCast<act::BaseProc>(mProcLink.getProc(nullptr)))
        proc->deleteLater(act::BaseProc::DeleteReason::Normal);

    mProcHandle.deleteProc();
    mEffectActors.freeBuffer();
    mSoundActors.freeBuffer();
}

// NON_MATCHING: only instruction scheduling and register allocation differ (the boolean mask and
// the heap selection are emitted in a different order); the logic is identical.
void EventXlinkInfo::init(bool flag, const al::ByamlIter* byaml, sead::Heap* heap,
                          res::Handle* pack) {
    const char* elink = "";
    byaml->tryGetStringByKey(&elink, "elink_user");
    const sead::SafeString elink_str(elink);

    const char* slink = "";
    byaml->tryGetStringByKey(&slink, "slink_user");
    const sead::SafeString slink_str(slink);

    if (elink_str.isEmpty() && slink_str.isEmpty())
        return;

    if (!heap)
        heap = act::BaseProcHeapMgr::instance()->getHeap();

    mHeap = heap;
    mFlag180 = flag & 1;

    mSLinkName = slink_str;
    mELinkName = elink_str;

    if (!slink_str.isEmpty()) {
        snd::SoundMgr::instance()->mResourceManager->loadBars(slink_str, &mResourceList, heap,
                                                              false, false, pack);
        mBarsLoadPending = true;
    }

    if (!elink_str.isEmpty()) {
        res::LoadRequest request;
        request.mLoadDataAlignment = 0x4000;
        request.mRequester = elink_str;
        request.mPackHandle = pack;

        sead::FormatFixedSafeString<128> path("Effect/%s.esetlist", elink_str.cstr());
        mHandle.requestLoad(path, &request, nullptr);
        mEsetlistLoading = true;
    }

    mLoadRequested = true;
}

// NON_MATCHING: the compiler merges the boolean return paths into a single epilogue and allocates
// registers differently from the original; the logic is identical.
bool EventXlinkInfo::finishLoad(bool check_only) {
    if (mELinkName.isEmpty() && mSLinkName.isEmpty())
        return true;

    if (!mLoadRequested)
        return false;

    if (mEsetlistLoading) {
        if (!mHandle.isReady())
            return false;
        mEsetlistLoading = false;
    }

    bool ready;
    if (!mProcCreated) {
        const bool created = createProc();
        ready = check_only;
        if (created) {
            ready = false;
            mProcCreated = true;
        }
    } else {
        ready = false;
    }

    if (mBarsLoadPending) {
        if (!mResourceList.loadBars(mSLinkName, nullptr))
            return false;
        mBarsLoadPending = false;
    }

    if (ready)
        return true;

    if (!mProcCreated)
        return false;

    if (mProcHandle.isAllocatedOrFailed()) {
        if (!mProcHandle.isProcReady()) {
            const bool failed = mProcHandle.hasProcCreationFailed();
            if (check_only)
                return failed;
            if (!failed)
                return false;
            mProcCreated = false;
            if (createProc())
                mProcCreated = true;
            return false;
        }

        auto* proc = static_cast<act::Actor*>(mProcHandle.releaseProc());
        proc->getActorFlags2().set(act::Actor::ActorFlag2::NoDistanceCheck);
        mProcLink.acquire(proc, false);

        if (!mResourceList.isReady())
            return true;

        if (!mProcLink.hasProc())
            return true;

        act::ActorLinkConstDataAccess accessor;
        if (act::acquireActor(&mProcLink, &accessor)) {
            if (auto* xlink = accessor.getXLink())
                xlink->setSLinkAssetInfoReader(&mResourceList);
        }
    }

    return true;
}

// NON_MATCHING: The parameter keys and the system bit value occupy different stack slots.
bool EventXlinkInfo::createProc() {
    sead::FixedSafeString<128> model_user;
    model_user.appendWithFormat("xlink:%s,%s", mELinkName.cstr(), mSLinkName.cstr());

    act::InstParamPack params;
    params->addModelUser(model_user);
    if (mFlag180) {
        params->addSystemBits();
        // The system actor path queries the proc heap but still requests creation on mHeap.
        act::BaseProcHeapMgr::instance()->getHeap();
    }

    if (mProcHandle.hasProcCreationFailed())
        mProcHandle.deleteProcIfFailed();

    return act::ActorCreator::instance()->requestCreateActor("DemoXLinkActor", mHeap, &mProcHandle,
                                                             &params, nullptr, 1);
}

void EventXlinkInfo::joinEvent(Event* event) {
    auto* actor = sead::DynamicCast<act::Actor>(mProcLink.getProc(nullptr));
    if (!actor)
        return;

    if (mProcHandle.isAllocatedOrFailed())
        mProcHandle.releaseAndWakeProc();
    else
        actor->wakeUp(act::BaseProc::SleepWakeReason::Normal);
    actor->setEvent(event, nullptr);
}

void EventXlinkInfo::leaveEvent() {
    if (auto* actor = sead::DynamicCast<act::Actor>(mProcLink.getProc(nullptr))) {
        actor->sleep(act::BaseProc::SleepWakeReason::Normal);
        actor->leaveEvent();
    }
}

bool EventXlinkInfo::shouldHideElectricCannons(const sead::SafeString& event_name,
                                               const sead::SafeString& entry_point) const {
    if (event_name == "Demo709_0" || event_name == "Demo721_0")
        return false;
    if (event_name == "Electric_Relic" && (entry_point == "Electric_Relic_BattleField01" ||
                                           entry_point == "Electric_Relic_BattleField02" ||
                                           entry_point == "Electric_Relic_BattleField03"))
        return false;
    return true;
}

bool EventXlinkInfo::isSoundHidden(const sead::SafeString& actor_name,
                                   const sead::SafeString& key) const {
    for (s32 i = 0; i < mSoundActors.size(); ++i) {
        if (mSoundActors[i].mName == actor_name && mSoundActors[i].mKey == key)
            return true;
    }
    return false;
}

const sead::SafeString& EventXlinkInfo::getEffectActorName(s32 index) const {
    return mEffectActors[index].mName;
}

const sead::SafeString& EventXlinkInfo::getEffectActorInstance(s32 index) const {
    return mEffectActors[index].mInstance;
}

const sead::SafeString& EventXlinkInfo::getEffectActorKey(s32 index) const {
    return mEffectActors[index].mKey;
}

}  // namespace ksys::evt
