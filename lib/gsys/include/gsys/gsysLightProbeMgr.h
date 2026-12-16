#pragma once

#include <cstddef>

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadReadWriteLock.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

/// Manager for the baked light probe volumes.
class LightProbeMgr : public agl::utl::IParameterIO, public sead::hostio::Node {
public:
    class ProbeVolumeMgr;
    class Grid;
    class SHIndexBuffer;
    class SHDataBuffer;
    class BoxProbeVolume;
    class DebugProbeDrawer;
    class DebugProbeInterp;

    LightProbeMgr();

private:
    agl::utl::IParameterObj mRootObj;               // 0x1d8
    agl::utl::Parameter<bool> mEnable;              // 0x208
    agl::utl::Parameter<u32> _228;                  // 0x228
    u64 _248 = 0;                                   // 0x248
    ProbeVolumeMgr* mProbeVolumeMgr = nullptr;      // 0x250
    DebugProbeDrawer* mDebugProbeDrawer = nullptr;  // 0x258
    u32 _260 = 0;                                   // 0x260
    u32 _264 = 1;                                   // 0x264
    bool _268 = false;                              // 0x268
    agl::utl::Parameter<f32> mIntensity;            // 0x270
    agl::utl::Parameter<sead::Color4f> mColor;      // 0x290
    agl::utl::Parameter<f32> mPosDistThre;          // 0x2b8
    f32 _2d8 = 4.0f;                                // 0x2d8
};

/// A grid descriptor for a light probe volume.
class LightProbeMgr::Grid : public agl::utl::IParameterObj {
public:
    Grid();
    ~Grid() override;

    /// Recomputes the voxel counts and the (clamped) bounds from the parameters.
    void setup();

    agl::utl::Parameter<sead::Vector3f> mAabbMinPos;    // 0x30
    agl::utl::Parameter<sead::Vector3f> mAabbMaxPos;    // 0x58
    agl::utl::Parameter<sead::Vector3f> mVoxelStepPos;  // 0x80
    sead::Vector3f mNumVoxels;                          // 0xa8
    sead::BoundBox3f mBoundBox;                         // 0xb4
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::Grid, 0xd0);

/// Interpolates between two probe volumes. It is debug-only, so its uniform buffers are declared
/// directly instead of going through a dedicated resource holder.
class LightProbeMgr::DebugProbeInterp : public sead::hostio::Node {
public:
    virtual ~DebugProbeInterp();

    void initialize(sead::Heap* heap);

private:
    u8 _8[0x18];                // 0x08
    agl::UniformBlock mBlock0;  // 0x20
    agl::UniformBlock mBlock1;  // 0x98
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::DebugProbeInterp, 0x110);

/// Buffer of SH indices used by a box probe volume.
class LightProbeMgr::SHIndexBuffer : public agl::utl::IParameterObj {
public:
    SHIndexBuffer();
    ~SHIndexBuffer() override;

    agl::utl::Parameter<u32> mType;               // 0x30
    agl::utl::Parameter<u32> mUsedIndexNum;       // 0x50
    agl::utl::Parameter<u32> mMaxIndexNum;        // 0x70
    agl::utl::ParameterBuffer<u32> mIndexBuffer;  // 0x90
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::SHIndexBuffer, 0xb8);

/// Buffer of SH coefficients used by a box probe volume.
class LightProbeMgr::SHDataBuffer : public agl::utl::IParameterObj {
public:
    SHDataBuffer();
    ~SHDataBuffer() override;

    agl::utl::Parameter<u32> mType;              // 0x30
    agl::utl::Parameter<u32> mMaxShDataNum;      // 0x50
    agl::utl::Parameter<u32> mUsedDataNum;       // 0x70
    agl::utl::Parameter<u32> mPerProbeFloatNum;  // 0x90
    agl::utl::ParameterBuffer<f32> mDataBuffer;  // 0xb0
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::SHDataBuffer, 0xd8);

/// A single axis-aligned light probe volume.
class LightProbeMgr::BoxProbeVolume : public agl::utl::IParameterList {
public:
    BoxProbeVolume();
    ~BoxProbeVolume() override;

    /// Returns the state of the voxel at \a index: 0 when all of its corner probes are usable,
    /// -3 when one is unset and -2 when one is disabled.
    s32 getVoxelState(u32 index) const;

    agl::utl::ParameterObj mParamObj;  // 0x48
    agl::utl::Parameter<u32> mIndex;   // 0x78
    sead::FixedSafeString<8> mName;    // 0x98
    agl::utl::Parameter<u32> mType;    // 0xb8
    Grid mGrid;                        // 0xd8
    SHIndexBuffer mShIndexBuffer;      // 0x1a8
    SHDataBuffer mShDataBuffer;        // 0x260
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::BoxProbeVolume, 0x338);

/// Renders debug visualisations of the light probes.
class LightProbeMgr::DebugProbeDrawer : public sead::hostio::Node {
public:
    bool createProbeUB_(int, sead::Heap*);

    /// Releases the probe uniform blocks and marks the cached probe state as invalid.
    void clearProbeUB() {
        if (!mHasProbeUB)
            return;

        mProbeNum = 0;
        mNumProbeBlocks = 0;
        mProbeBlocks.freeBuffer();
        mProbeShBlocks.freeBuffer();
        mHasProbeUB = false;
    }

    sead::Heap* mHeap = nullptr;                // 0x08
    LightProbeMgr* mLightProbeMgr = nullptr;    // 0x10
    ProbeVolumeMgr* mProbeVolumeMgr = nullptr;  // 0x18
    bool mHasProbeUB = false;                   // 0x20
    u8 _21[3];                                  // 0x21
    u32 _24 = 0;                                // 0x24
    u32 mProbeNum = 0;                          // 0x28
    u32 mSavedProbeNum = 0;                     // 0x2c
    u32 _30 = 0;                                // 0x30
    u8 _34[4];                                  // 0x34
    void* _38 = nullptr;                        // 0x38
    /// Per-volume cache identifier; reset to -1 when the probe caches are invalidated.
    s32 mVolumeCacheId[16];  // 0x40
    u8 _80[0x280 - 0x80];    // 0x80
    /// Number of probe uniform block chunks the drawer allocates.
    u32 mNumProbeBlocks = 0;  // 0x280
    u8 _284[4];               // 0x284
    /// Probe uniform blocks; one block covers 512 probes with one vector each.
    sead::Buffer<agl::UniformBlock> mProbeBlocks;  // 0x288
    /// Probe SH uniform blocks; one block covers the SH coefficients of the same 512 probes.
    sead::Buffer<agl::UniformBlock> mProbeShBlocks;  // 0x298
    /// Cached voxel index of each probe of every box probe volume; -1 when the slot is free.
    sead::SafeArray<sead::SafeArray<s32, 256>, 16> mVoxelIndexCache;  // 0x2a8
    /// Probe counter value at the time the matching slot of mVoxelIndexCache was written.
    sead::SafeArray<sead::SafeArray<s32, 256>, 16> mVoxelCacheStamp;  // 0x42a8
    u8 _82a8[0x84a0 - 0x82a8];                                        // 0x82a8
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::DebugProbeDrawer, 0x84a0);

/// Manages the box probe volumes, including their serialisation.
class LightProbeMgr::ProbeVolumeMgr : public agl::utl::IParameterIO, public sead::hostio::Node {
public:
    struct InitArg {
        virtual ~InitArg();

        sead::Vector3f mAabbMin{-500.0f, -500.0f, -500.0f};  // 0x08
        sead::Vector3f mAabbMax{500.0f, 500.0f, 500.0f};     // 0x14
        sead::Vector3f mVoxelStep{100.0f, 100.0f, 100.0f};   // 0x20
        u32 mNumBoxes = 16;                                  // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x30);

    ProbeVolumeMgr();
    ~ProbeVolumeMgr() override;

    bool initialize(const InitArg& arg, sead::Heap* heap, sead::Heap* hio_heap, LightProbeMgr* mgr);
    void finalize();
    void addParameters(u32 num, bool enabled, sead::Heap* heap);

private:
    /// Exposes the protected mutation helpers of sead::ListImpl for the local ordering list.
    struct EntryList : sead::ListImpl {
        using sead::ListImpl::erase;
        using sead::ListImpl::insertAfter;
        using sead::ListImpl::nth;
        using sead::ListImpl::pushBack;
    };

    /// A box probe volume and the list node used to order the boxes while parameters are added.
    struct Entry {
        BoxProbeVolume* mBox;      // 0x00
        sead::ListNode mListNode;  // 0x08

        /// The first word doubles as the free-list link while the entry is unused.
        Entry*& nextFree() { return *reinterpret_cast<Entry**>(this); }
        Entry* nextFree() const { return *reinterpret_cast<Entry* const*>(this); }

        static Entry* fromNode(sead::ListNode* node) {
            return reinterpret_cast<Entry*>(reinterpret_cast<u8*>(node) -
                                            offsetof(Entry, mListNode));
        }
    };

    bool preWrite_() const override;
    void postWrite_() const override;
    bool preRead_() override;
    void postRead_() override;

    u32 mGeneration = 0;                            // 0x1d8
    agl::utl::IParameterObj mParamObj;              // 0x1e0
    agl::utl::Parameter<u32> mVersion;              // 0x210
    agl::utl::Parameter<f32> mDirLightIndirect;     // 0x230
    agl::utl::Parameter<f32> mPointLightIndirect;   // 0x250
    agl::utl::Parameter<f32> mSpotLightIndirect;    // 0x270
    agl::utl::Parameter<f32> mEmissionScale;        // 0x290
    agl::utl::Parameter<u32> mUsedBoxNum;           // 0x2b0
    sead::Buffer<BoxProbeVolume> mBoxes;            // 0x2d0
    Grid mRootGrid;                                 // 0x2e0
    DebugProbeDrawer* mDebugProbeDrawer = nullptr;  // 0x3b0
    LightProbeMgr* mLightProbeMgr = nullptr;        // 0x3b8
    sead::ReadWriteLock mReadWriteLock;             // 0x3c0
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::ProbeVolumeMgr, 0x478);

}  // namespace gsys
