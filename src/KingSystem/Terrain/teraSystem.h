#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Terrain/teraNodeGroup.h"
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
