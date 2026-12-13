/**
 * @brief UI Layout implementation.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <nn/ui2d/ui2d_Types.h>

// Extended copy of the nnware header. The upstream header does not declare the
// layout-size accessor that some decompiled UI code needs, so it is added here.
namespace nn::ui2d {

/// A layout rectangle, expressed relative to the layout's origin.
struct Rect {
    float left;    // 0x00
    float top;     // 0x04
    float right;   // 0x08
    float bottom;  // 0x0c
};

class AnimTransform;
class Pane;

class Layout {
public:
    Layout();

    virtual ~Layout();

    virtual void DeleteAnimTransform(nn::ui2d::AnimTransform*);
    virtual void BindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::AnimTransform*);
    virtual void UnbindAnimation(nn::ui2d::Pane*);
    virtual void UnbindAllAnimation();

    virtual void Animate();
    virtual void UpdateAnimFrame(float frame);
    virtual void AnimateAndUpdateAnimFrame(float frame);

    static void SetAllocator(void* (*)(size_t, size_t, void*), void (*)(void*, void*), void*);
    static void AllocateMemory(size_t, size_t);
    static void AllocateMemory(size_t);
    static void FreeMemory(void* src);

    Pane* GetPane() const { return mPane; }

    /// Size of the layout.
    const Size& GetSize() const { return mSize; }

    /// Rectangle of the layout, centred on the origin.
    Rect GetLayoutRect() const;

private:
    uint64_t _8;
    uint64_t _10;
    Pane* mPane;
    uint64_t _20;
    Size mSize;
    uint64_t _30;

    uint64_t _40;
    uint64_t _48;
    uint64_t _50;
    uint64_t _58;
    uint64_t _60;

    static void* g_pAllocateFunction;
    static void* g_pFreeFunction;
};
}  // namespace nn::ui2d
