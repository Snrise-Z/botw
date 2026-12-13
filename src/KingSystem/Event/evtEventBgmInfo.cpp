#include "KingSystem/Event/evtEventBgmInfo.h"
#include <heap/seadHeap.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Sound/sndBgmEntryList.h"
#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndMusicMgr.h"
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSceneBgmEmitter.h"
#include "KingSystem/Sound/sndSceneSoundCtrl.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

EventBgmInfo::EventBgmInfo() : mName(sead::SafeString::cEmptyString) {}

EventBgmInfo::~EventBgmInfo() {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (!mEntries[i].isEmpty())
            snd::SoundMgr::instance()->mBgmMgr->mBgmEntryList->release(mEntries[i]);
    }

    mEntries.freeBuffer();

    if (!mName.isEmpty())
        snd::SoundMgr::instance()->mResourceManager->mMusicMgr.remove(mName);
}

// NON_MATCHING: the original sets up the arguments for the SceneBgmEmitter::load call before
// the receiver; this only changes the instruction order.
void EventBgmInfo::init(const sead::SafeString& name, sead::Heap* heap, bool is_main,
                        const al::ByamlIter& iter, res::Handle* handle) {
    if (is_main) {
        mName = name;
        snd::SoundMgr::instance()->mSceneSoundCtrl->mSceneBgmEmitter.load(mName, handle, 0);
    }

    al::ByamlIter bgm;
    if (!iter.tryGetIterByKey(&bgm, "bgm"))
        return;

    s32 num = bgm.getSize();
    if (num < 1)
        return;

    mEntries.tryAllocBuffer(num, heap);

    for (s32 i = 0; i < num; ++i) {
        al::ByamlIter entry;
        if (!bgm.tryGetIterByIndex(&entry, i))
            continue;

        const char* entry_name;
        if (!entry.tryGetStringByKey(&entry_name, "name"))
            continue;

        if (snd::SoundMgr::instance()->mBgmMgr->mBgmEntryList->acquire(entry_name))
            mEntries[i].format(entry_name);
    }
}

// The name is already stored in mName by init(), so it is not used here.
bool EventBgmInfo::finishLoad(const sead::SafeString& name) {
    bool ready = true;

    if (!mName.isEmpty())
        ready = snd::SoundMgr::instance()->mSceneSoundCtrl->mSceneBgmEmitter.isReady(mName);

    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries[i].isEmpty())
            continue;

        if (!snd::SoundMgr::instance()->mBgmMgr->mBgmEntryList->isReady(mEntries[i])) {
            ready = false;
            break;
        }
    }

    return ready;
}

}  // namespace ksys::evt
