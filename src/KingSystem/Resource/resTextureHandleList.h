#pragma once

#include <container/seadOffsetList.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

class TextureHandleListEntry;

class TextureHandleList {
public:
    struct InitArg {
        sead::Heap* heap;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x8);

    TextureHandleList(sead::Heap* heap);
    virtual ~TextureHandleList();

    bool init(const InitArg& arg);

    /// Releases all texture handles tracked by this list.
    void clearAllCache();

private:
    sead::CriticalSection mCriticalSection;             // 0x08
    sead::OffsetList<TextureHandleListEntry> mEntries;  // 0x48
};
KSYS_CHECK_SIZE_NX150(TextureHandleList, 0x60);

}  // namespace ksys::res
