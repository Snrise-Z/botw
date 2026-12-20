#pragma once

#include <nn/font/font_Util.h>

// Declaration for the nn::ui2d resource accessor. The nnware headers in this repository only
// forward-declare it, but the decompiled eui UI code derives from it, so it is modelled here
// (including the runtime type information the derived class builds on).

namespace nn::ui2d {

class ResourceAccessor {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    ResourceAccessor();
    virtual ~ResourceAccessor();
};

}  // namespace nn::ui2d
