#pragma once

#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Handle;
}

// Declarations for the (not yet decompiled) eui UI library types that
// ksys::ui::ArcResourceMgr and ksys::ui::ArcResource derive from.
namespace eui {

class ArcResourceMgr : public sead::ListImpl {
public:
    class ArcResource;

    ArcResourceMgr();
    virtual ~ArcResourceMgr();

    virtual void loadArchivesInDirectory(sead::Heap* heap, const sead::SafeString& path);
    virtual void loadArchive(sead::Heap* heap, const sead::SafeString& path);
    virtual void* findArchiveData(const sead::SafeString& name) const;
    virtual void unloadAllArchives();
    virtual void addArchiveToList(ArcResource* archive);
    virtual void eraseArchiveFromList(ArcResource* archive);
    virtual void findArcResource(const sead::SafeString& name) const;

protected:
    // Offset of the list node inside ArcResource.
    s32 mNodeOffset = 0x20;  // 0x1c
};
KSYS_CHECK_SIZE_NX150(ArcResourceMgr, 0x20);

class ArcResourceMgr::ArcResource : public sead::IDisposer {
public:
    ArcResource(ArcResourceMgr* mgr, const sead::SafeString& name, void* data);
    virtual ~ArcResource();

    sead::ListNode mListNode;           // 0x20
    ArcResourceMgr* mArcResourceMgr;    // 0x30
    sead::FixedSafeString<0x40> mName;  // 0x38
    void* mData;                        // 0x90
    void* mFile;                        // 0x98
};
KSYS_CHECK_SIZE_NX150(ArcResourceMgr::ArcResource, 0xa0);

}  // namespace eui
