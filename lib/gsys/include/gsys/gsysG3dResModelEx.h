#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace g3d {
class ResModel;
}
}  // namespace nn

namespace gsys {

/// A model resource extension that wraps a single model from a .bfres file.
class G3dResModelEx {
public:
    /// Returns the name of the wrapped model. The name in the file is prefixed with a two byte
    /// length, so the prefix is skipped.
    const char* getName() const {
        return *reinterpret_cast<const char* const*>(reinterpret_cast<const u8*>(mResModel) +
                                                     0x10) +
               2;
    }

private:
    u8 _0[0x10];
    nn::g3d::ResModel* mResModel;  // 0x10
};

}  // namespace gsys
