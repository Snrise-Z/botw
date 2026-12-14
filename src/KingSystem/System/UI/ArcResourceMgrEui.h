#pragma once

#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <prim/seadPtrUtil.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
namespace res {
class Handle;
}
}  // namespace ksys

namespace eui {

class ArcResourceMgr : public sead::ListImpl {
public:
    class ArcResource;
    class OneTimeBinaryResourceFactory;

    ArcResourceMgr();
    virtual ~ArcResourceMgr();

    virtual void loadArchivesInDirectory(sead::Heap* heap, const sead::SafeString& path);
    virtual void loadArchive(sead::Heap* heap, const sead::SafeString& path);
    virtual void* findArchiveData(const sead::SafeString& name) const;
    virtual void unloadAllArchives();
    virtual void addArchiveToList(ArcResource* archive);
    virtual void eraseArchiveFromList(ArcResource* archive);
    // The real eui implementation returns the matching archive (or null). The extra defaulted
    // parameter makes ksys' void-returning findArcResource a distinct, appended virtual
    // instead of an override, matching the original vtable layout (clang 4.0.1 rejects hiding
    // a virtual with a non-covariant return type).
    virtual const ArcResource* findArcResource(const sead::SafeString& name, s32 = 0) const;

    static void finalizeInitializedShaderResource(void* archiveData);

protected:
    ArcResource* listNodeToObj(const sead::ListNode* node) const {
        return static_cast<ArcResource*>(sead::PtrUtil::addOffset(node, -mNodeOffset));
    }

    sead::ListNode* objToListNode(const ArcResource* obj) const {
        return static_cast<sead::ListNode*>(sead::PtrUtil::addOffset(obj, mNodeOffset));
    }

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

class ArcResourceMgr::OneTimeBinaryResourceFactory : public sead::DirectResourceFactoryBase {
    SEAD_RTTI_OVERRIDE(OneTimeBinaryResourceFactory, sead::DirectResourceFactoryBase)

public:
    OneTimeBinaryResourceFactory() = default;
    ~OneTimeBinaryResourceFactory() override = default;

    sead::DirectResource* newResource_(sead::Heap* heap, s32 alignment) override;

private:
    // Storage for the single resource the factory hands out; constructed in place on first use.
    alignas(sead::DirectResource) u8 mResourceStorage[sizeof(sead::DirectResource)];  // 0x78
    bool mResourceCreated;                                                            // 0x98
};
KSYS_CHECK_SIZE_NX150(ArcResourceMgr::OneTimeBinaryResourceFactory, 0xa0);

}  // namespace eui
