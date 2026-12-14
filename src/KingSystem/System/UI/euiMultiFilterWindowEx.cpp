#include "KingSystem/System/UI/euiMultiFilterWindowEx.h"

#include <basis/seadNew.h>
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"

namespace eui {

// NON_MATCHING: the compiler schedules the texture info's sentinel and vtable-pointer stores in a
// different order than the original; the stores, the calls and the control flow are identical.
MultiFilterWindowEx::MultiFilterWindowEx(const nn::ui2d::ResWindow* res,
                                         const nn::ui2d::ResWindow* res2,
                                         const nn::ui2d::BuildArgSet& args)
    : WindowEx(res, res2, args), mFrameBufferMultiFilter(nullptr) {
    sead::Heap* heap = GetNwAllocatorHeap();
    mFrameBufferMultiFilter = new (heap, 8) FrameBufferMultiFilter();
    mFrameBufferMultiFilter->initialize(heap, *this, static_cast<LayoutEx*>(args.mLayout));
}

// NON_MATCHING: the compiler schedules the texture info's sentinel and vtable-pointer stores in a
// different order than the original; the stores, the calls and the control flow are identical.
MultiFilterWindowEx::MultiFilterWindowEx(const MultiFilterWindowEx& other, LayoutEx* layout)
    : WindowEx(other) {
    sead::Heap* heap = GetNwAllocatorHeap();
    mFrameBufferMultiFilter = new (heap, 8) FrameBufferMultiFilter();
    mFrameBufferMultiFilter->initialize(heap, *this, layout);
}

MultiFilterWindowEx::~MultiFilterWindowEx() {
    if (mFrameBufferMultiFilter) {
        delete mFrameBufferMultiFilter;
        mFrameBufferMultiFilter = nullptr;
    }
}

void MultiFilterWindowEx::DrawSelf(nn::ui2d::DrawInfo& draw_info,
                                   nn::gfx::CommandBuffer& command_buffer) {
    DrawInfoEx& draw_info_ex = static_cast<DrawInfoEx&>(draw_info);
    if (draw_info_ex.mIsCapturing)
        return;

    agl::TextureData* texture = mFrameBufferMultiFilter->captureAndFilter(*this, draw_info_ex);
    if (texture) {
        mFrameBufferMultiFilter->applyTextureDataToWindowMaterial(this, &mTextureInfo, texture,
                                                                  draw_info_ex);
        nn::ui2d::Window::DrawSelf(draw_info, command_buffer);
        mFrameBufferMultiFilter->freeResultTexture(texture);
    } else {
        nn::ui2d::Window::DrawSelf(draw_info, command_buffer);
    }
}

}  // namespace eui
