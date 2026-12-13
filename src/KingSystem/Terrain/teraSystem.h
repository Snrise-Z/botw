#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <container/seadTreeMap.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <nn/gfx/gfx_ResUserData.h>
#include <prim/seadSafeString.h>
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

class ImageResourceMgr {
    void procUnloadResidualRequest();
};

class ResourceHolder;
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

namespace sead {
class Heap;
}

namespace ksys {

namespace res {
class Handle;
}

/// Argument bundle passed to CreateTeraSystem.
struct TeraSystemCreateArg {
    sead::Heap* heap = nullptr;     // 0x00
    void* _8 = nullptr;             // 0x08
    void* _10 = nullptr;            // 0x10
    void* _18 = nullptr;            // 0x18
    res::Handle* handle = nullptr;  // 0x20
    bool flag = false;              // 0x28
};
KSYS_CHECK_SIZE_NX150(TeraSystemCreateArg, 0x30);

ksys::tera::System* CreateTeraSystem(const TeraSystemCreateArg& arg);

}  // namespace ksys
