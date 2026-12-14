#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/Utils/Types.h"

// Declarations for the (not yet decompiled) eui UI library base class that
// uking::ui::SlideObject derives from.
namespace eui {

class LayoutEx;

/// Base class of every UI control.
class ControlBase {
public:
    ControlBase();

    virtual const char* getClassName() const;
    NN_RUNTIME_TYPEINFO_BASE()

    virtual ~ControlBase();

    virtual void Update(f32);

    LayoutEx* getLayout() const { return mLayout; }

public:
    nn::util::IntrusiveListNode m_Link;  // 0x08

protected:
    void* mPaneData;    // 0x18
    LayoutEx* mLayout;  // 0x20
};
KSYS_CHECK_SIZE_NX150(ControlBase, 0x28);

}  // namespace eui
