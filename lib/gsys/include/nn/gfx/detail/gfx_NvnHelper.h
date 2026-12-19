#pragma once

#include <nn/gfx/gfx_Enum.h>
#include <nvn/nvn.h>

namespace nn::gfx::detail {

/// Partial model of the gfx helper that converts the gfx enumerations to their NVN counterparts.
/// Only the conversion the decompiled code needs is declared here.
class Nvn {
public:
    static NVNformat GetAttributeFormat(AttributeFormat format);
};

}  // namespace nn::gfx::detail
