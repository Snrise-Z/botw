#pragma once

#include <cstddef>

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <lght/aglSH.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadReadWriteLock.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class ShaderProgram;

namespace lght {
class LocalLightMapObj;
}  // namespace lght
}  // namespace agl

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

    struct InitArg {
        u32 mNumViews;  // 0x00
    };

    LightProbeMgr();
    ~LightProbeMgr();

    /// Clears the flag that requests the light probe data to be refreshed.
    void calc();
    void calcView(u32 view_index, const sead::Matrix44f& proj, const sead::Matrix34f& view);
    void calcGPU();
    void calcGPU(u32 view_index);
    void drawDebug(agl::DrawContext* draw_context, int view_index) const;

    /// Allocates the probe volume manager and, when \a hio_heap is given, the debug probe drawer.
    void initialize(const InitArg& arg, sead::Heap* heap, sead::Heap* hio_heap);
    /// Releases the debug probe drawer and finalises the probe volume manager.
    void cleanup();

    /// Refreshes the spherical harmonics and light probe data of \a obj; returns whether valid
    /// probe data was found for the object's position.
    bool updateObj(agl::lght::LocalLightMapObj* obj) const;

    /// Identifier of the light probe data the manager currently exposes.
    s32 getSHDataId() const;

private:
    friend class ModelDynamicEnvInfo;
    friend class ModelSceneGI;

    /// Looks up the spherical harmonics for \a pos in the probe volumes and, when \a mode selects
    /// the trilinear lookup, interpolates between the voxel's probes.
    bool getInterpolatedSH_(sead::SafeArray<f32, 27>* out, const sead::Vector3f& pos,
                            u32 mode) const;
    /// Interpolates between the eight probes of one voxel of \a box.
    s32 getSHTriLinear_(sead::SafeArray<f32, 27>* out, const BoxProbeVolume* box, int box_index,
                        const sead::Vector3f& pos) const;
    /// Returns the coefficients of the probe nearest to \a pos in one voxel of \a box.
    s32 getSHNearest_(sead::SafeArray<f32, 27>* out, const BoxProbeVolume* box, int box_index,
                      const sead::Vector3f& pos) const;

    /// Records that the voxel \a voxel_index of the volume \a box_index was used for the probes
    /// the debug drawer draws.
    void updateVoxelCache_(int box_index, u32 voxel_index) const;

    agl::utl::IParameterObj mRootObj;   // 0x1d8
    agl::utl::Parameter<bool> mEnable;  // 0x208
    agl::utl::Parameter<u32> _228;      // 0x228
    /// Set while the light probe data has to be refreshed.
    bool mSHDataDirty;                    // 0x248
    u8 _249[0x7];                         // 0x249
    ProbeVolumeMgr* mProbeVolumeMgr;      // 0x250
    DebugProbeDrawer* mDebugProbeDrawer;  // 0x258
    u32 _260 = 0;                         // 0x260
    /// Selects the lookup used by getInterpolatedSH_: 1 interpolates the voxel's probes, anything
    /// else returns the nearest one.
    u32 mInterpolationMode = 1;  // 0x264
    /// Makes getInterpolatedSH_ stop looking in further volumes when a lookup hits a disabled
    /// voxel instead of falling back to the next volume.
    bool mStopOnDisabled = false;               // 0x268
    agl::utl::Parameter<f32> mIntensity;        // 0x270
    agl::utl::Parameter<sead::Color4f> mColor;  // 0x290
    agl::utl::Parameter<f32> mPosDistThre;      // 0x2b8
    /// The squared distance the light map object's position may differ from the model's before it
    /// is moved to the model's position.
    f32 mPositionUpdateDistanceSq = 4.0f;  // 0x2d8
};

/// A grid descriptor for a light probe volume.
class LightProbeMgr::Grid : public agl::utl::IParameterObj {
public:
    Grid();
    ~Grid() override;

    /// Recomputes the voxel counts and the (clamped) bounds from the parameters.
    void setup();

    /// Returns the index of the voxel \a pos lies in, or -1 when it is outside the bounds.
    s32 getVoxelIndex(const sead::Vector3f& pos) const;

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
    DebugProbeInterp() {
        mSH.fillZero();
        _180 = -1;
    }
    virtual ~DebugProbeInterp();

    void initialize(sead::Heap* heap);

    bool _08 = false;                           // 0x08
    sead::Vector3f _0c = sead::Vector3f::zero;  // 0x0c
    f32 _18 = 2.0f;                             // 0x18
    /// Receives the position of the interpolated probe.
    agl::UniformBlock mPosBlock;  // 0x20
    /// Receives the SH coefficients of the interpolated probe.
    agl::UniformBlock mShBlock;  // 0x98
    agl::lght::SH mSH;           // 0x110
    u32 _17c;                    // 0x17c
    s32 _180;                    // 0x180
};
KSYS_CHECK_SIZE_NX150(LightProbeMgr::DebugProbeInterp, 0x188);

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
    DebugProbeDrawer();
    virtual ~DebugProbeDrawer();

    void initialize(u32 num, sead::Heap* heap);
    void finalize();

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

    void setUpShader_(sead::Heap* heap);
    void createProbeUB_(int num, sead::Heap* heap);

    /// The uniform block of the debug probe shader for one view.
    struct ViewBlock {
        u8 _0[0x70];               // 0x00
        agl::UniformBlock mBlock;  // 0x70, receives the SH coefficients of a probe
    };
    KSYS_CHECK_SIZE_NX150(ViewBlock, 0xe8);

    sead::Heap* mHeap = nullptr;                // 0x08
    LightProbeMgr* mLightProbeMgr = nullptr;    // 0x10
    ProbeVolumeMgr* mProbeVolumeMgr = nullptr;  // 0x18
    bool mHasProbeUB = false;                   // 0x20
    u8 _21[3];                                  // 0x21
    u32 _24 = 0;                                // 0x24
    u32 mProbeNum = 0;                          // 0x28
    u32 mSavedProbeNum = 0;                     // 0x2c
    /// Number of per-view shader blocks that mViewBlocks holds.
    u32 mNumViewBlocks = 0;            // 0x30
    ViewBlock* mViewBlocks = nullptr;  // 0x38
    /// Per-volume cache identifier; reset to -1 when the probe caches are invalidated.
    s32 mVolumeCacheId[16];                 // 0x40
    f32 _80 = 50.0f;                        // 0x80
    agl::VertexAttribute mVertexAttribute;  // 0x88
    /// Scales the colours the probes are drawn with.
    f32 mColorScale = 8.0f;  // 0x268
    u32 _26c = 1;            // 0x26c
    /// The shader programs the probes are drawn with.
    sead::Buffer<agl::ShaderProgram*> mShaderPrograms;  // 0x270
    /// Number of probe uniform block chunks the drawer allocates.
    u32 mNumProbeBlocks = 0;  // 0x280
    /// Probe uniform blocks; one block covers 512 probes with one vector each.
    sead::Buffer<agl::UniformBlock> mProbeBlocks;  // 0x288
    /// Probe SH uniform blocks; one block covers the SH coefficients of the same 512 probes.
    sead::Buffer<agl::UniformBlock> mProbeShBlocks;  // 0x298
    /// Cached voxel index of each probe of every box probe volume; -1 when the slot is free.
    sead::SafeArray<sead::SafeArray<s32, 256>, 16> mVoxelIndexCache;  // 0x2a8
    /// Value that is stored in mVoxelCacheStamp when the matching slot of mVoxelIndexCache is
    /// filled in.
    sead::SafeArray<sead::SafeArray<s32, 256>, 16> mVoxelCacheStamp;  // 0x42a8
    s32 mCacheStamp = 60;                                             // 0x82a8
    agl::lght::SH mSH;                                                // 0x82ac
    DebugProbeInterp mInterp;                                         // 0x8318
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
    friend class LightProbeMgr;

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
