#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiDrawInfoEx.h"

namespace eui {

/// Base class of every UI screen.
class AnimButton;
class BoxCursorNode;

class Screen : public sead::IDisposer, public sead::hostio::Node {
public:
    enum class OpenOption : s32;
    enum class CloseOption : s32;

    Screen();
    virtual ~Screen();

    SEAD_RTTI_BASE(Screen)

    virtual bool isEnableControl() const;
    virtual void open(OpenOption option);
    virtual void close(CloseOption option);
    virtual void doDraw_(const DrawInfoEx::RenderBufferInfo* info);

public:
    bool isOpened() const;
    bool isClosed() const;
    bool isOpening() const;
    bool isClosing() const;

private:
    u8 _28[0x108 - 0x28];  // not yet decompiled
};

}  // namespace eui
