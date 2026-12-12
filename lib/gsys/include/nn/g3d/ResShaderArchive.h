#pragma once

namespace nn {
namespace g3d {

/// Shading model dictionary embedded in a model resource (.bfres).
///
/// This is a partial declaration: only the method used by ksys::mii::ModelCreator through
/// gsys::ModelResource is exposed here.
class ResShaderArchive {
public:
    /// Returns the shading model with the given name, or null if it does not exist.
    void* FindShadingModel(const char* name) const;
};

}  // namespace g3d
}  // namespace nn
