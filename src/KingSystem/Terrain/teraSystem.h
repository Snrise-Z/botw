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
#include "KingSystem/Terrain/teraHeldResource.h"
#include "KingSystem/Terrain/teraHeldUnit.h"
#include "KingSystem/Terrain/teraImageResource.h"
#include "KingSystem/Terrain/teraImageResourceHandle.h"
#include "KingSystem/Terrain/teraImageResourceRequest.h"
#include "KingSystem/Terrain/teraNodeGroup.h"
#include "KingSystem/Terrain/teraResourceHolder.h"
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

/// One vertex of an aperture map tile. The two heights are stored as fixed-point values with
/// 13 fractional bits; copyApertureMapTileColumnClamped() saturates them back to s16.
struct ApertureMapVertex {
    struct Heights {
        s16 x;  // 0x00
        s16 y;  // 0x02
    };

    Heights mHeights;  // 0x00
    u8 _04[4];         // 0x04
    u8 mFlag;          // 0x08
    u8 _09[7];         // 0x09
    u64 _10;           // 0x10
    u32 _18;           // 0x18
    u32 _1c;           // 0x1c
};
KSYS_CHECK_SIZE_NX150(ApertureMapVertex, 0x20);

/// The second vertex attribute of an aperture map tile; its meaning is still unknown.
struct ApertureMapAttribute {
    u64 _0;  // 0x00
    u64 _8;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ApertureMapAttribute, 0x10);

/// Holds the source and destination buffers of a tile column of an aperture map.
struct ApertureMapTileBuffers {
    void* _0;                            // 0x00
    ApertureMapVertex* mSrcVertex;       // 0x08
    ApertureMapAttribute* mSrcAttrib;    // 0x10
    u8* mSrcFlags;                       // 0x18
    ApertureMapVertex* mDstVertex;       // 0x20
    ApertureMapAttribute* mDstAttrib;    // 0x28
    u8* mDstFlags;                       // 0x30
};

void copyApertureMapTileColumnClamped(ApertureMapTileBuffers* buffers,
                                      const ApertureMapVertex::Heights* heights, s32 x, s32 y,
                                      s32 count);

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

    /// Counter bumped whenever the scene's image resources change.
    u32 getVersion() const { return mVersion; }

private:
    u8 _0[0xd8];
    sead::Buffer<NodeGroup> mNodeGroups;  // 0xd8
    u8 _e8[0x1330 - 0xe8];                // 0xe8
    u32 mVersion;                         // 0x1330
};

class System {
public:
    static System* instance();
    // System::instance() is declared out-of-line here even though the original inlines it;
    // reading the singleton pointer directly keeps the call sites' code identical.
    static System* sInstance;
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
