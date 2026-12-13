#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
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

}  // namespace ksys::evt
