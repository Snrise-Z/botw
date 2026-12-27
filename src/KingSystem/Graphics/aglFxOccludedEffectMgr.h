#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglFxOfxBase.h"
#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglVertexBuffer.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemBlock.h"
#include "common/aglTextureData.h"
#include "environment/aglEnvObjBuffer.h"

namespace sead {
class Heap;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
class RenderTargetDepth;
class VertexAttribute;
}  // namespace agl

namespace gsys {
class EffectLensFlareMgr;
}  // namespace gsys

namespace agl::fx {

/// The manager that owns the occluded effects.
class OccludedEffectMgr {
    friend class gsys::EffectLensFlareMgr;

public:
    /// The arguments used to create the occluded effects and their presets.
    class CreateArg {
    public:
        virtual ~CreateArg();

        /// Searches the name of the given preset among the presets of the preset type with the
        /// given index. Returns the index of the preset, or -1 when there is none.
        s32 searchPresetTypeIndex(const OfxBase::PresetBase* preset, int preset_type_index) const;

    private:
        // The base classes and the members in between have not been decompiled yet.
        u8 _8[0x138 - 8];  // 0x008
        /// The buffer that holds the presets of every preset type.
        const agl::env::EnvObjBuffer* mpPresetBuffer;  // 0x138
        u8 _140[0x34c - 0x140];                        // 0x140
        /// The EnvObj type id of every preset type.
        s32 mPresetType[0x80];   // 0x34c
        u8 _54c[0x74c - 0x54c];  // 0x54c
        /// The number of presets of every preset type.
        s32 mPresetNum[0x80];  // 0x74c
    };

    /// One occluded effect texture: the texture itself, its name and the placement of the
    /// texture on the effect's volume mesh.
    class TextureInfo : public agl::utl::IParameterObj {
    public:
        /// The placement of one texture: the name of the texture it refers to and whether it is a
        /// quarter-resolution texture.
        class Placement {
        public:
            Placement(s32 index, TextureInfo* texture_info);

        private:
            /* 0x000 */ s32 mIndex;
            /// The index of the referenced texture, or -1 while no texture is referenced.
            /* 0x004 */ s32 mRefTexIndex;
            /* 0x008 */ agl::utl::Parameter<sead::FixedSafeString<64>> mRefTexName;
            /* 0x078 */ agl::utl::Parameter<bool> mIsQuarter;
        };
        KSYS_CHECK_SIZE_NX150(Placement, 0x98);

        ~TextureInfo() override;

    private:
        /* 0x030 */ s32 mIndex;
        /* 0x038 */ sead::FixedSafeString<256> mName;
        /* 0x150 */ TextureSampler mSampler;
        /// Whether the sampler refers to a valid texture.
        /* 0x2c0 */ bool mIsValid;
        /* 0x2c8 */ Placement mPlacement;
    };
    KSYS_CHECK_SIZE_NX150(TextureInfo, 0x360);

    /// One vertex of an occluded effect's volume mesh.
    struct Vtx {
        sead::Vector2f mPosition;  // 0x0
        sead::Vector2f mTexCoord;  // 0x8
    };

    /// The resource data shared by the occluded effects.
    class Resource {
    public:
        /// The texture and name of one occluded effect resource.
        class ResTexInfo {
        public:
            /* 0x000 */ TextureSampler mSampler;
            /* 0x170 */ TextureData mTextureData;
            /* 0x298 */ sead::FixedSafeString<256> mName{""};
        };
        KSYS_CHECK_SIZE_NX150(ResTexInfo, 0x3b0);

        /// Sets up the resource from the given binary and stores the given name.
        bool setupWithBinary(void* binary, const sead::SafeString& name);

    private:
        /* 0x000 */ sead::FixedSafeString<512> mName;
        /* 0x218 */ void* mBinary = nullptr;
        /* 0x220 */ s32 mNumTexInfo = 0;
        /* 0x228 */ sead::Buffer<ResTexInfo> mTexInfo;
        /* 0x238 */ void* mEmbeddedFile = nullptr;
        /* 0x240 */ sead::FixedSafeString<256> mAglofxName;
        /* 0x358 */ bool mHasEmbeddedAglofx = false;
    };
    KSYS_CHECK_SIZE_NX150(Resource, 0x360);

    /// Returns the Ofx instance of type T with the given index, or nullptr if there is none.
    template <typename T>
    T* getOfx(int index);

    s32 searchOfxTypeIndex(s32 type_id) const {
        for (s32 i = 0; i < mNumOfxTypes; ++i) {
            if (mOfxType[i] == type_id)
                return i;
        }
        return -1;
    }

    s32 getPresetType(int type_index) const { return mPresetType[type_index]; }
    const OfxBase::PresetBase* getPresetByIndex(int type_index, int index) const;

    void getVertexAttrQuad(VertexAttribute* attr, sead::Heap* heap) const;
    void getVertexAttrQuadDouble(VertexAttribute* attr, sead::Heap* heap) const;
    void getVertexAttrOctagon(VertexAttribute* attr, sead::Heap* heap) const;
    void getVertexAttrOctagonDouble(VertexAttribute* attr, sead::Heap* heap) const;

    void calc();
    void calcView(int view_index, const sead::Matrix34f& view_matrix,
                  const sead::Matrix44f& projection_matrix, f32 near_distance, f32 far_distance,
                  f32 fovy, f32 aspect, const sead::Vector2f& offset);
    void updateGPU();
    void updateViewGPU(int view_index, const agl::RenderBuffer& render_buffer) const;
    void draw(agl::DrawContext* draw_context, int view_index,
              const agl::RenderBuffer& render_buffer, const sead::Viewport& viewport,
              const agl::RenderTargetDepth& depth) const;
    void drawDebug(agl::DrawContext* draw_context, int view_index) const;

private:
    /// Builds the vertex and index streams of the quad and octagon volume meshes.
    void createVtxStream_(sead::Heap* heap);

    // The base classes and the members up to 0x310 (parameters, effect resources and texture
    // placements) have not been decompiled yet.
    u8 _0[0x310];  // 0x000

    /// The buffer that holds the effect instances and the presets of every type.
    agl::env::EnvObjBuffer* mpEnvObjBuffer;  // 0x310
    /// The number of registered effect types.
    s32 mNumOfxTypes;        // 0x318
    u8 _31c[0x324 - 0x31c];  // 0x31c
    /// The EnvObj type id of every effect type.
    sead::SafeArray<s32, 0x80> mOfxType;  // 0x324
    /// The preset type paired with each registered effect type.
    sead::SafeArray<s32, 0x80> mPresetType;  // 0x524
    /// The number of registered effect instances of every effect type.
    sead::SafeArray<s32, 0x80> mNumOfx;  // 0x724
    u8 _924[0x2120 - 0x924];             // 0x924

    GPUMemBlock<Vtx> mQuadVertexMemBlock;        // 0x2120
    VertexBuffer mQuadVertexBuffer;              // 0x2158
    GPUMemBlock<u16> mQuadIndexMemBlock;         // 0x2278
    IndexStream mQuadIndexStream;                // 0x22b0
    GPUMemBlock<Vtx> mQuadVertexMemBlockDouble;  // 0x2310
    VertexBuffer mQuadVertexBufferDouble;        // 0x2348
    GPUMemBlock<u16> mQuadIndexMemBlockDouble;   // 0x2468
    IndexStream mQuadIndexStreamDouble;          // 0x24a0

    GPUMemBlock<Vtx> mOctagonVertexMemBlock;        // 0x2500
    VertexBuffer mOctagonVertexBuffer;              // 0x2538
    GPUMemBlock<u16> mOctagonIndexMemBlock;         // 0x2658
    IndexStream mOctagonIndexStream;                // 0x2690
    GPUMemBlock<Vtx> mOctagonVertexMemBlockDouble;  // 0x26f0
    VertexBuffer mOctagonVertexBufferDouble;        // 0x2728
    GPUMemBlock<u16> mOctagonIndexMemBlockDouble;   // 0x2848
    IndexStream mOctagonIndexStreamDouble;          // 0x2880
};
KSYS_CHECK_SIZE_NX150(OccludedEffectMgr, 0x28e0);

}  // namespace agl::fx
