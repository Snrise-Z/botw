#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiDrawInfoEx.h"

namespace eui {

/// Base class of every UI screen.
class AnimButton;
class BoxCursorMgr;
class BoxCursorNode;
class LayoutEx;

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

    /// Looks up a parts layout by name in this screen's layout.
    LayoutEx* findPartsLayout_(const char* name);
    /// @return the box cursor node that is currently active, if any.
    BoxCursorNode* getBoxCursorNode_() const;
    /// @return the box cursor manager, which is null until the screen creates one.
    BoxCursorMgr* getBoxCursorMgr_() const { return mBoxCursorMgr; }

private:
    u8 _28[0x30 - 0x28];

protected:
    LayoutEx* mLayout;  // 0x30

private:
    u8 _38[0x60 - 0x38];

protected:
    BoxCursorMgr* mBoxCursorMgr;  // 0x60

private:
    u8 _68[0x108 - 0x68];  // not yet decompiled
};

}  // namespace eui
