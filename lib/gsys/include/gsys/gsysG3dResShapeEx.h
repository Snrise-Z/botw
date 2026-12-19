#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

#include <common/aglDisplayList.h>
#include <common/aglDrawContext.h>
#include <common/aglGPUMemAddr.h>
#include <g3d/aglModelShaderAttribute.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysG3dResModelEx.h"
#include "gsys/gsysModelShaderProgram.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShape;
class ResShadingModel;
}  // namespace nn::g3d

namespace agl::g3d {
class ModelShaderSampler;
}  // namespace agl::g3d

namespace gsys {

class G3dResMaterialEx;
class MemBuffer;
class ModelAssignRenderInfo;

namespace ModelEnum {
enum class ShaderAssignType;
}  // namespace ModelEnum

/// A shape extension that wraps a single shape from a .bfres file.
class G3dResShapeEx : public sead::hostio::Node {
public:
    /// The shader assignment state of one slot of the shape.
    ///
    /// The shader program is shared between slots that resolve to the same shader, so the two
    /// indices mark the slot (at or before this one) whose render info and resource display list
    /// this slot reuses.
    struct AssignInfo {
        /// Whether the shape owns the shader attribute / sampler or only references a shared one.
        enum Flag {
            Flag_OwnsShaderAttribute = 1 << 0,
            Flag_OwnsShaderSampler = 1 << 1,
        };

        u8 mFlags;            // 0x00: AssignInfo::Flag
        u8 mRenderInfoIndex;  // 0x01
        u8 mResourceDlIndex;  // 0x02

        nn::g3d::ResShadingModel* mResShadingModel;        // 0x08
        ModelShaderProgram mShaderProgram;                 // 0x10
        agl::g3d::ModelShaderAttribute* mShaderAttribute;  // 0x20
        agl::g3d::ModelShaderSampler* mShaderSampler;      // 0x28

        u16 mDisplayListSize;                    // 0x30
        u16 mDisplayListOffset;                  // 0x32
        agl::DisplayList* mResourceDisplayList;  // 0x38
    };
    KSYS_CHECK_SIZE_NX150(AssignInfo, 0x40);

    /// Statistics of one shader assignment, used to estimate the rendering cost of a shape. The
    /// values are averaged over the shapes of a material and written to the material's uniform
    /// block; the original's calcShaderInfo() does not compute them yet, so they are all zero.
    struct ShaderInfo {
        u32 mStat0;  // 0x00
        u32 mStat1;  // 0x04
        u32 mStat2;  // 0x08
        u32 mStat3;  // 0x0c
        u32 _10;     // 0x10
    };
    KSYS_CHECK_SIZE_NX150(ShaderInfo, 0x14);

    /// Flags of a shape, stored in mFlags.
    enum Flag : u8 {
        /// The shape has no instance display lists of its own, so its display list memory is only
        /// used for the material resource display lists.
        Flag_NoInstanceDisplayList = 1 << 0,
    };

    G3dResShapeEx();
    virtual ~G3dResShapeEx();

    /// Returns the memory needed to hold a shape built from `res_shape`.
    static u64 calcRequiredMemorySize(const nn::g3d::ResShape* res_shape);

    /// Returns the size of the display lists the shape needs.
    u64 calcRequiredDisplayListSize() const;

    void initialize(const G3dResModelEx* model, nn::g3d::ResShape* res_shape,
                    G3dResMaterialEx* material, MemBuffer* buffer, sead::Heap* heap);
    void setResShape(nn::g3d::ResShape* res_shape);
    void updateShapeName(const G3dResModelEx* model, int index);
    void bindShader(G3dResModelEx* model, sead::BitFlag<u32> flag, sead::Heap* heap);
    u64 calcInstanceDisplayListSize(ModelEnum::ShaderAssignType assign_type, int index,
                                    bool flag) const;
    void constructResourceDL(G3dResMaterialEx* material, sead::Heap* heap);
    void activateResource(agl::DrawContext* context, const G3dResMaterialEx* material,
                          ModelEnum::ShaderAssignType assign_type, int index) const;
    void updateResourceDL(const G3dResMaterialEx* material);
    u64 setDisplayListMemory(const G3dResMaterialEx* material, agl::GPUMemAddr<u8> addr, u64 size);
    void calcShaderInfo(ModelEnum::ShaderAssignType assign_type, int index, ShaderInfo* info) const;
    void createShapeDL(sead::UnsafeArray<ModelAssignRenderInfo*, 60>* infos,
                       sead::Heap* heap) const;
    void destroyShapeDL(sead::UnsafeArray<ModelAssignRenderInfo*, 60>* infos) const;
    void updateKey(int index, const G3dResMaterialEx* material);

    const sead::SafeString& getName() const { return mName; }

    AssignInfo* getAssignInfo(int index) { return &mAssignInfos[index]; }

    /// The shape resource the extension wraps.
    nn::g3d::ResShape* getResShape() const { return mResShape; }

    /// The display list that holds the shape's instance draw commands.
    agl::DisplayList* getDisplayLists() const { return mDisplayLists; }

private:
    friend class G3dResModelEx;

    nn::g3d::ResShape* mResShape;                     // 0x08
    sead::UnsafeArray<AssignInfo, 60> mAssignInfos;   // 0x10
    agl::DisplayList* mDisplayLists;                  // 0x0f10
    u16 mKey;                                         // 0x0f18
    u16 mNameHash;                                    // 0x0f1a
    u8 mFlags;                                        // 0x0f1c
    u8 mBufferNum;                                    // 0x0f1d
    u16 mInstanceCount;                               // 0x0f1e
    agl::GPUMemAddr<u8> mDisplayListMemAddr;          // 0x0f20
    u32 mDisplayListSize;                             // 0x0f38
    u32 mRequiredDisplayListSize;                     // 0x0f3c
    u32 mShaderOptionFlags;                           // 0x0f40
    sead::FixedSafeString<128> mName;                 // 0x0f48
    agl::g3d::ModelShaderAttribute mShaderAttribute;  // 0x0fe0
};
KSYS_CHECK_SIZE_NX150(G3dResShapeEx, 0x1190);

}  // namespace gsys
