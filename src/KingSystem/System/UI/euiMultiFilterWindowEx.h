#pragma once

#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiFrameBufferMultiFilter.h"
#include "KingSystem/System/UI/euiWindowEx.h"
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

namespace eui {

/// A window that runs a multi filter over a texture captured from itself before drawing.
class MultiFilterWindowEx : public WindowEx {
public:
    MultiFilterWindowEx(const nn::ui2d::ResWindow* res, const nn::ui2d::ResWindow* res2,
                        const nn::ui2d::BuildArgSet& args);
    MultiFilterWindowEx(const MultiFilterWindowEx& other, LayoutEx* layout);
    ~MultiFilterWindowEx() override;

    NN_RUNTIME_TYPEINFO(WindowEx)

    void DrawSelf(nn::ui2d::DrawInfo& draw_info, nn::gfx::CommandBuffer& command_buffer) override;

private:
    FrameBufferMultiFilter* mFrameBufferMultiFilter;  // 0x138
    nn::ui2d::TextureInfo mTextureInfo;               // 0x140
};
KSYS_CHECK_SIZE_NX150(MultiFilterWindowEx, 0x160);

}  // namespace eui
