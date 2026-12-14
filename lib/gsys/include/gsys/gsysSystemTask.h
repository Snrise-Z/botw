#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>

namespace sead {
class Heap;
}

namespace gsys {

/// The system task that drives the game's main loop. The real class lives in Nintendo's gsys
/// library, which is not part of this repository.
class SystemTask {
public:
    static SystemTask* instance() { return sInstance; }

    void __auto0(s32 value);

    /// Runs the per-frame calculation step of the system task.
    void invokeCalcFrame_();

    /// The description used to create the system task. The agl renderer and the various gsys
    /// managers are configured from these settings. A copy of this is kept inside SystemTask.
    struct CreateArg {
        CreateArg();
        virtual ~CreateArg();

        s32 _08;                             // 0x08
        sead::Heap* mHeap;                   // 0x10
        sead::Heap* mDebugHeap;              // 0x18
        sead::Vector2i mDisplaySize[2];      // 0x20
        sead::Vector2i mFrameBufferSize[2];  // 0x30
        u64 _40;                             // 0x40
        u64 _48;                             // 0x48
        u64 _50;                             // 0x50
        u64 _58;                             // 0x58
        u64 _60;                             // 0x60
        u64 _68;                             // 0x68
        u64 _70;                             // 0x70
        bool _78;                            // 0x78
        bool _79;                            // 0x79
        bool _7a;                            // 0x7a
        bool _7b;                            // 0x7b
        bool _7c;                            // 0x7c
        bool _7d;                            // 0x7d
        u64 _80;                             // 0x80
        bool _88;                            // 0x88
        u32 _8c;                             // 0x8c
        u32 _90;                             // 0x90
        u32 _94;                             // 0x94
        u32 _98;                             // 0x98
        bool _9c;                            // 0x9c
        u64 _a0;                             // 0xa0
        u64 _a8;                             // 0xa8
        u32 _b0;                             // 0xb0
        u32 _b4;                             // 0xb4
        u32 _b8;                             // 0xb8 (not initialized by the constructor)
        bool _bc;                            // 0xbc
    };
    static_assert(sizeof(CreateArg) == 0xc0, "CreateArg size mismatch");

    /// A single node of the system task's debug/loading detail tree.
    class DetailNode : public sead::hostio::Node {
    public:
        virtual ~DetailNode();

        sead::Vector3f mScale;  // 0x08
        void* _18;              // 0x18
    };
    static_assert(sizeof(DetailNode) == 0x20, "DetailNode size mismatch");

    // 0x00: not decompiled yet.
    u8 _0[0x28];

    /// Renderer flags; 0x40000 enables the debug layer.
    u32 mFlags = 0;  // 0x28

    static SystemTask* sInstance;
};

}  // namespace gsys
