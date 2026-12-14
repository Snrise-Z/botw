#pragma once

#include <prim/seadSafeString.h>

namespace nn::g3d {

class ResShaderProgram;

/// A shading model of a shader archive.
class ResShadingModel {
public:
    const ResShaderProgram* FindStaticOption(const sead::SafeStringBase<char>& name) const;
};

}  // namespace nn::g3d
