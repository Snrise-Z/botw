#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/ui2d/ui2d_ControlBase.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/Utils/Types.h"

// Declarations for the (not yet decompiled) eui UI library base class that
// uking::ui::SlideObject derives from.
namespace eui {

class LayoutEx;

/// Base class of every UI control.
class ControlBase : public nn::ui2d::ControlBase {
public:
    ControlBase();

    virtual const char* getClassName() const;
    NN_RUNTIME_TYPEINFO_BASE()

    virtual ~ControlBase();

    virtual void Update(f32);

    LayoutEx* getLayout() const { return mLayout; }

    // Public so that the control lists owned by other classes can be declared.
    nn::util::IntrusiveListNode m_Link;  // 0x08
    /// Name of the pane that this control was built from.
    const char* mName;  // 0x18

protected:
    LayoutEx* mLayout;  // 0x20
};
KSYS_CHECK_SIZE_NX150(ControlBase, 0x28);

}  // namespace eui
