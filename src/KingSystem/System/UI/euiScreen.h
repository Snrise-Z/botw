#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace eui {

/// Base class of every UI screen.
class Screen {
public:
    virtual ~Screen();

    SEAD_RTTI_BASE(Screen)

public:
    bool isOpened() const;
    bool isClosed() const;
    bool isOpening() const;
    bool isClosing() const;
};

}  // namespace eui
