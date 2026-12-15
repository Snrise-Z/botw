#pragma once

#include <nn/ui2d/ui2d_Pane.h>

// Declaration for the (not yet decompiled) eui parts type. Parts make up a screen's layout and
// inherit the pane interface, including the extra user data lookup.

namespace nn::ui2d {
class ResParts;
}  // namespace nn::ui2d

namespace eui {

class LayoutEx;

class PartsEx : public nn::ui2d::Pane {
public:
    PartsEx(const nn::ui2d::ResParts* res, const nn::ui2d::ResParts* res2,
            const nn::ui2d::BuildArgSet& args);
    PartsEx(const PartsEx& other);
    ~PartsEx() override;

    // Declared out of line (and not yet defined by the decomp): the original calls this type-info
    // getter out of line instead of inlining it, so the macro-generated inline definition is
    // replaced by this declaration.
    [[gnu::noinline]] static const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic();

    const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const override {
        return GetRuntimeTypeInfoStatic();
    }

private:
    // Fields used by code that has not been decompiled yet.
    u8 _e0[0x10];  // 0xe0

public:
    /// The layout that this parts pane belongs to. Set when the parts are built.
    LayoutEx* mLayout;  // 0xf0
};

}  // namespace eui
