#pragma once

#include <basis/seadTypes.h>

namespace uking::ui {

/// Global UI manager. Only the parts used by already decompiled code are modelled.
class Manager {
public:
    static Manager* instance() { return sInstance; }

    // TODO: model the rest of the class and give these fields meaningful names.
    u8 _0[0x64c24];
    u32 _64c24;
    u32 _64c28;
    u32 _64c2c;
    u8 _64c30;

private:
    static Manager* sInstance;
};

}  // namespace uking::ui
