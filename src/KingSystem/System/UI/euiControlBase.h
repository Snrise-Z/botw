#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

// Declarations for the (not yet decompiled) eui UI library base class that
// uking::ui::SlideObject derives from.
namespace eui {

class LayoutEx;

/// Base class of every UI control.
class ControlBase {
public:
    ControlBase();
    virtual ~ControlBase();

    virtual const char* getClassName() const;
    virtual const sead::RuntimeTypeInfo::Interface* GetRuntimeTypeInfo() const;

    virtual void Update(f32);

    LayoutEx* getLayout() const { return mLayout; }

private:
    void* _8;           // 0x08
    void* _10;          // 0x10
    u64 _18;            // 0x18
    LayoutEx* mLayout;  // 0x20
};
KSYS_CHECK_SIZE_NX150(ControlBase, 0x28);

}  // namespace eui
