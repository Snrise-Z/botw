#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gsys/gsysIModelProcedural.h>
#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class ClusteredRenderer : public gsys::IModelProcedural {
    SEAD_RTTI_OVERRIDE(ClusteredRenderer, IModelProcedural)
public:
    /// A model that is instantiated for a cluster.
    struct Model {
        const char* name;        // 0x00
        res::ResDerived handle;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Model, 0x58);

    /// A single actor of a cluster.
    struct Actor {
        void* _00;                // 0x00
        void* effect;             // 0x08
        sead::BoundBox3f bounds;  // 0x10
        bool _28;                 // 0x28
        u8 _29[7];                // 0x29
        void* model;              // 0x30
    };
    KSYS_CHECK_SIZE_NX150(Actor, 0x38);

    /// A single instance of an actor inside a cell.
    struct Instance {
        sead::Matrix34f matrix;   // 0x00
        u32 clusterIndex;         // 0x30
        sead::Vector3f position;  // 0x34
        f32 scale;                // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x44);

    /// A cell of the spatial grid that clusters belong to.
    struct Cell {
        sead::BoundBox3f bounds;   // 0x00
        sead::BoundBox3f bounds2;  // 0x18
        u32* mask;                 // 0x30
        u32 count;                 // 0x38
        u8 _3c[4];                 // 0x3c
        Instance* instances;       // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Cell, 0x48);

    /// The data that is loaded from a cluster resource.
    struct Cluster {
        sead::Buffer<Cell*> cells;             // 0x00
        sead::Buffer<Actor> actors;            // 0x10
        sead::Buffer<Model> models;            // 0x20
        sead::Buffer<const char*> mainModels;  // 0x30
        sead::Buffer<const char*> bfres;       // 0x40
        u8 _50[0x10];                          // 0x50
        sead::Heap* heap;                      // 0x60
        sead::Atomic<u32> status;              // 0x68
        u8 _6c[8];                             // 0x6c
        f32 offsetX;                           // 0x74
        f32 offsetY;                           // 0x78
        u8 _7c[4];                             // 0x7c
        void* _80;                             // 0x80
        u32* mask;                             // 0x88
        u32 id;                                // 0x90
    };

    void startThread();

    /// Loads a cluster resource and builds the spatial index for it.
    u32 load(Cluster* cluster, res::Handle* handle, u32 id);

private:
    u8 _e0[0xb8];               // 0xe0
    sead::CriticalSection mCS;  // 0x198
};

}  // namespace ksys::act
