#include "KingSystem/Sound/sndBgmEntryList.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndBgmEntry.h"
#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

BgmEntryList::~BgmEntryList() = default;

BgmEntry* BgmEntryList::find(const sead::SafeString& name) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    for (auto& entry : mEntries) {
        if (entry.getName() == name)
            return &entry;
    }
    return nullptr;
}

BgmEntryList* getBgmEntryList() {
    return SoundMgr::instance()->mBgmMgr->mBgmEntryList;
}

}  // namespace ksys::snd
