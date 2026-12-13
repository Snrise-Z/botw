#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <container/seadTList.h>
#include <container/seadTreeMap.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <nn/gfx/gfx_ResUserData.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Terrain/teraNodeGroup.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

class Scene;
class Tera;

// TODO:
class ApertureMaps {
    void updateMap();
};
class ApertureMapsCollector {
    void allocateImage();
    void releaseImage();
};

class NodeGroupData;

class Core {
public:
    class Grass;
    class Model;
    class Tree;

    static sead::ExpHeap* makeHeap(u32 size, const sead::SafeString& name, sead::Heap* parent,
                                   sead::Heap::HeapDirection direction);

    void releaseAllNodeGroups();

private:
    u8 _0[0x168];
    sead::OffsetList<Scene> mScenes;  // 0x168
};

class ImageResourceMgr;
class ResourceHolder;

// A handle to an image resource that is loaded through the resource system.
struct ImageResourceHandle {
    void* mUnit;   // 0x00
    u16 mFlags;    // 0x08
    u16 mId;       // 0x0a
    u32 _0c;       // 0x0c
    s32 mIndex;    // 0x10
    u8 _14[0x0c];  // 0x14
};
KSYS_CHECK_SIZE_NX150(ImageResourceHandle, 0x20);

// An element of a ResourceHolder's resource list.
class HeldResource {
public:
    ImageResourceHandle* getHandle() const;  // 0x710110860c
    void* getUnit() const;                   // 0x7101107760

    u8 _0[0x20];                   // 0x00
    ImageResourceHandle* mHandle;  // 0x20
    void* mUnit;                   // 0x28
};

// An element of a ResourceHolder's unit list.
class HeldUnit {
public:
    u8 _0[8];     // 0x00
    u8 mFlags;    // 0x08
    u8 _9[0x38];  // 0x09
    u8 mId;       // 0x41
};

// Holds the resources referenced by an unload request.
class ResourceHolder {
public:
    u8 _0[0x40];                            // 0x00
    ImageResourceHandle mHandle1;           // 0x40
    ImageResourceHandle mHandle2;           // 0x60
    u8 _80[0x08];                           // 0x80
    sead::TList<HeldResource*> mResources;  // 0x88
    sead::TList<HeldUnit*> mUnits;          // 0xa0
};

// A residual image resource that is unloaded asynchronously.
class ImageResource {
public:
    sead::ListNode mListNode;     // 0x00
    sead::ListNode mListNode2;    // 0x10
    ImageResourceHandle mHandle;  // 0x20
    u8 _30[0x10];                 // 0x30
    ResourceHolder* mHolder;      // 0x40
    u8 mField48[0x08];            // 0x48
    u8 _50[0x40];                 // 0x50
    void* mNext;                  // 0x90
    void* mPrev;                  // 0x98
};

// A request to unload an image resource.
class ImageResourceRequest {
public:
    sead::ListNode mListNode;          // 0x00
    sead::ListNode mListNode2;         // 0x10
    s32 mState;                        // 0x20
    u8 mIndex;                         // 0x24
    u8 _25[3];                         // 0x25
    void* mResource;                   // 0x28
    ResourceHolder* mHolder;           // 0x30
    u16 mType;                         // 0x38
    u16 mId;                           // 0x3a
    u32 mTime;                         // 0x3c
    ImageResourceHandle mHandle;       // 0x40
    u8 _60[0x20];                      // 0x60
    ImageResource* mResidualResource;  // 0x80
};

// Not decompiled yet.
bool checkImageResourceHandle(const ImageResourceHandle* handle, void* const* table,
                              ResourceHolder* holder, u16 id);
void* findImageResourceHandle(ResourceHolder* holder, void* key);
void cleanupImageResourceHandle(void* handle, ImageResource* res);

class ImageResourceMgr {
public:
    s32 procUnloadResidualRequest();

private:
    // Not decompiled yet.
    s32 processRequest_(ImageResourceRequest* req, bool flag);
    void updateQueue_();
    void releaseResource_(ImageResource* res);
    s32 processRequestState_(ImageResourceRequest* req);
    s32 processRequestState2_(ImageResourceRequest* req);

    bool isVersionCurrent_(const ImageResourceRequest* req) const;

    u8 _0[0x28];                       // 0x000
    sead::CriticalSection mLock;       // 0x028
    sead::CriticalSection mListLock;   // 0x068
    sead::FixedSafeString<256> mName;  // 0x0a8

    sead::OffsetList<ImageResource> mResourcePoolA[256];           // 0x1c0
    sead::OffsetList<ImageResource> mResourcePoolB[256];           // 0x19c0
    sead::OffsetList<ImageResource> mResourceRequests;             // 0x31c0
    u8 _31d8[0x10];                                                // 0x31d8
    sead::OffsetList<ImageResourceRequest> mResidualRequests;      // 0x31e8
    sead::OffsetList<ImageResourceRequest> mPendingRequests;       // 0x3200
    sead::OffsetList<ImageResourceRequest> mPendingByIndex[256];   // 0x3218
    sead::OffsetList<ImageResourceRequest> mDeferredRequests;      // 0x4a18
    sead::OffsetList<ImageResourceRequest> mDeferredByIndex[256];  // 0x4a30

    u8 _6230[0x62d8 - 0x6230];  // 0x6230
    void* mResourceMgrs[8];     // 0x62d8
    u8 _6318[0x6470 - 0x6318];  // 0x6318
    u16 mRequestId;             // 0x6470
    u8 mRetryCount;             // 0x6472
    u8 mFlags;                  // 0x6473
};

class Scene {
    void exportFileBinary();

public:
    void releaseAllNodeGroups();

private:
    u8 _0[0xd8];
    sead::Buffer<NodeGroup> mNodeGroups;  // 0xd8
};

class System {
public:
    static System* instance();
    void allocateApertureMapsCollectorImage(sead::Heap* heap);
    void loadScene();

    Tera* getTera() const { return mTera; }

private:
    u8 _0[0xa50];   // 0x000
    Tera* mTera{};  // 0xa50
};

// Maps a material attribute name to its attribute index.
using AttributeMap = sead::TreeMap<sead::SafeString, s32>;

class Water {
public:
    struct AttributeIndexes {
        s32 main;  // 0x00
        s32 sub;   // 0x04
    };

    void setUpAttributeTable(sead::Heap* heap, const AttributeMap* mainMap,
                             const AttributeMap* subMap);

private:
    u8 _0[0x6f0];                                      // 0x000
    nn::gfx::ResUserData* mNameUserData{};             // 0x6f0
    nn::gfx::ResUserData* mGroupUserData{};            // 0x6f8
    nn::gfx::ResUserData* mFileUserData{};             // 0x700
    nn::gfx::ResUserData* mArrayIndexUserData{};       // 0x708
    nn::gfx::ResUserData* mAttributeUserData{};        // 0x710
    nn::gfx::ResUserData* mAttributeSubUserData{};     // 0x718
    sead::Buffer<AttributeIndexes> mAttributeTable{};  // 0x720
};

bool checkTeraSystemStatus();

}  // namespace ksys::tera
