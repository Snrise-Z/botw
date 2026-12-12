#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

class Scene;

// TODO:
class ApertureMaps {
    void updateMap();
};
class ApertureMapsCollector {
    void allocateImage();
    void releaseImage();
};

class NodeGroupData;

// An entry in a Scene's node group buffer. The actual node group object lives
// elsewhere and is pointed to by mData.
class NodeGroup {
public:
    NodeGroupData* mData;  // 0x0

private:
    u8 _8[0x88];
};
KSYS_CHECK_SIZE_NX150(NodeGroup, 0x90);

class NodeGroupData {
public:
    // Releases the meshes managed by this node group.
    void release(Scene* scene, u32 flags);
};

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
};

class Water {
    void setUpAttributeTable();
};

bool checkTeraSystemStatus();

}  // namespace ksys::tera
