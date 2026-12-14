#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_LayoutSizeView.h>
#include "KingSystem/Utils/Types.h"

namespace nn::font {
template <typename T>
class TagProcessorBase;
}

namespace nn::ui2d {

class AnimResource;
class AnimTransform;
class BuildResultInformation;
class DrawInfo;
class GroupContainer;
class Pane;
class ResourceAccessor;
class TextSearcher;
struct BuildArgSet;
struct BuildResSet;
struct ResAnimationBlock;

/// A UI layout: the pane tree and animations loaded from a .bflyt resource.
class Layout {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    /// The data set that a parts layout is built from.
    struct PartsBuildDataSet {
        u8 _00[0x10];      // 0x00
        Pane* mPartsPane;  // 0x10
        u64 _18;           // 0x18
        u64 _20;           // 0x20
        u64 _28;           // 0x28
    };

    Layout();
    virtual ~Layout();

    virtual void DeleteAnimTransform(AnimTransform*);
    virtual void BindAnimation(AnimTransform*);
    virtual void UnbindAnimation(AnimTransform*);
    virtual void UnbindAnimation(Pane*);
    virtual void UnbindAllAnimation();
    virtual void BindAnimationAuto(gfx::Device*, const AnimResource&);
    virtual void Animate();
    virtual void UpdateAnimFrame(f32 frame);
    virtual void AnimateAndUpdateAnimFrame(f32 frame);
    virtual void Calculate(DrawInfo& draw_info, bool arg);
    virtual void Draw(DrawInfo& draw_info, gfx::CommandBuffer& command_buffer);
    virtual void SetTagProcessor(font::TagProcessorBase<u16>* processor);
    virtual bool BuildImpl(BuildResultInformation*, gfx::Device*, const void*, ResourceAccessor*,
                           const BuildArgSet&, const PartsBuildDataSet*);
    virtual bool BuildPartsImpl(BuildResultInformation*, gfx::Device*, const void*,
                                const PartsBuildDataSet*, BuildArgSet&, BuildResSet&, u32);
    virtual Pane* BuildPaneObj(BuildResultInformation*, gfx::Device*, u32 type, const void* res,
                               const void* res2, const BuildArgSet&);
    virtual Layout* BuildPartsLayout(BuildResultInformation*, gfx::Device*, const char* name,
                                     const PartsBuildDataSet&, const BuildArgSet&);
    virtual void CalculateImpl(DrawInfo& draw_info, bool arg);

    static void SetAllocator(void* (*)(size_t, size_t, void*), void (*)(void*, void*), void*);
    static void* AllocateMemory(size_t, size_t);
    static void* AllocateMemory(size_t);
    static void FreeMemory(void* src);

    Pane* GetPane() const { return mPane; }
    const void* GetLayoutResourceData(const char* name) const;

protected:
    u64 _8;                               // 0x08
    u64 _10;                              // 0x10
    Pane* mPane;                          // 0x18
    GroupContainer* mGroupContainer;      // 0x20
    u64 _28;                              // 0x28
    u64 _30;                              // 0x30
    u64 _38;                              // 0x38
    ResourceAccessor* mResourceAccessor;  // 0x40
    u64 _48;                              // 0x48
    u64 _50;                              // 0x50
    u64 _58;                              // 0x58
};
KSYS_CHECK_SIZE_NX150(Layout, 0x60);

}  // namespace nn::ui2d
