/**
 * @brief UI Layout implementation.
 */

#pragma once

// Local override of the nnware header. The decompiled layout cloning code assigns the layout's
// root pane, so the inline setter the original header provides is declared here as well.

#include <cstddef>
#include <cstdint>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_LayoutNameView.h>

namespace nn::font {
template <typename T>
class TagProcessorBase;
}  // namespace nn::font

namespace nn::ui2d {
class AnimResource;
class AnimTransform;
class BuildResultInformation;
class DrawInfo;
class GraphicsResource;
class Pane;
class ResourceAccessor;
struct BuildArgSet;
struct BuildResSet;

class Layout {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    /// The panes and resources a parts layout is built from.
    struct PartsBuildDataSet {
        uint8_t _00[0x10];  // 0x00
        Pane* mPartsPane;   // 0x10
        uint64_t _18;       // 0x18
        uint64_t _20;       // 0x20
        uint64_t _28;       // 0x28
    };

    Layout();

    virtual ~Layout();

    virtual void DeleteAnimTransform(nn::ui2d::AnimTransform*);
    virtual void BindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::Pane*);
    virtual void UnbindAllAnimation();

    virtual void BindAnimationAuto(gfx::Device*, const AnimResource&);

    virtual void Animate();
    virtual void UpdateAnimFrame(float frame);
    virtual void AnimateAndUpdateAnimFrame(float frame);

    virtual void Calculate(DrawInfo&, bool);
    virtual void Draw(DrawInfo&, gfx::CommandBuffer&);
    virtual void SetTagProcessor(font::TagProcessorBase<unsigned short>*);

    virtual bool BuildImpl(BuildResultInformation*, gfx::Device*, const void*, ResourceAccessor*,
                           const BuildArgSet&, const PartsBuildDataSet*);
    virtual bool BuildPartsImpl(BuildResultInformation*, gfx::Device*, const void*,
                                const PartsBuildDataSet*, BuildArgSet&, BuildResSet&, unsigned int);
    virtual Pane* BuildPaneObj(BuildResultInformation*, gfx::Device*, unsigned int, const void*,
                               const void*, const BuildArgSet&);
    virtual Layout* BuildPartsLayout(BuildResultInformation*, gfx::Device*, const char*,
                                     const PartsBuildDataSet&, const BuildArgSet&);
    virtual void CalculateImpl(DrawInfo&, bool);

    static void SetAllocator(void* (*)(size_t, size_t, void*), void (*)(void*, void*), void*);
    static void* AllocateMemory(size_t, size_t);
    static void* AllocateMemory(size_t size) { return AllocateMemory(size, 4); }
    static void FreeMemory(void* src);

    Pane* GetPane() const { return mPane; }
    void SetPane(Pane* pane) { mPane = pane; }

private:
    uint64_t _8;
    uint64_t _10;
    Pane* mPane;
    uint64_t _20;
    float _28;
    float _2c;
    uint64_t _30;

    uint64_t _40;
    uint64_t _48;
    uint64_t _50;
    uint64_t _58;

    static void* (*g_pAllocateFunction)(size_t, size_t, void*);
    static void (*g_pFreeFunction)(void*, void*);
    static void* g_pAllocateUserData;
};
}  // namespace nn::ui2d
