#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace eui {

/// Base class of every UI screen.
class AnimButton;
class BoxCursorNode;

class Screen {
public:
    enum class OpenOption : s32;
    enum class CloseOption : s32;

    virtual ~Screen();

    SEAD_RTTI_BASE(Screen)

    virtual bool isEnableControl() const;
    virtual void open(OpenOption option);
    virtual void close(CloseOption option);

public:
    bool isOpened() const;
    bool isClosed() const;
    bool isOpening() const;
    bool isClosing() const;
};

}  // namespace eui
