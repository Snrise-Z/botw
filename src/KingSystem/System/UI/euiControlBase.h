#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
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

    virtual void onSetupLayout(bool immediate);
    virtual void onSetupLayout2(bool immediate);
    virtual void onPostUpdate();
    virtual void onRefreshContents();
    virtual void onReleaseContents();
    virtual void onCursorSettled();
    virtual void onOpenStart();
    virtual void onOpenEnd();
    virtual void onCloseStart();
    virtual void onCloseEnd();

    LayoutEx* getLayout() const { return mLayout; }

protected:
    void* _8;           // 0x08
    void* _10;          // 0x10
    void* _18;          // 0x18
    LayoutEx* mLayout;  // 0x20
};
KSYS_CHECK_SIZE_NX150(ControlBase, 0x28);

}  // namespace eui
