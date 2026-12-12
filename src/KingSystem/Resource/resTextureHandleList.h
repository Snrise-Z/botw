#pragma once

#include <container/seadOffsetList.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

class TextureHandleListEntry;

class TextureHandleList {
public:
    TextureHandleList(sead::Heap* heap);
    virtual ~TextureHandleList();

private:
    sead::CriticalSection mCriticalSection;             // 0x08
    sead::OffsetList<TextureHandleListEntry> mEntries;  // 0x48
};
KSYS_CHECK_SIZE_NX150(TextureHandleList, 0x60);

}  // namespace ksys::res
