#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_Types.h>
#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

class ResShadingModel;

/// Shading model dictionary embedded in a model resource (.bfres).
///
/// This is a partial declaration: only the members used by gsys are exposed here.
class ResShaderArchive {
public:
    /// Returns the shading model with the given name, or null if it does not exist.
    void* FindShadingModel(const char* name);

    /// Prepares the archive for the given graphics device.
    void Setup(nn::gfx::Device* device, void* arg, u64 size);
    /// Releases the graphics resources of the archive.
    void Cleanup(nn::gfx::Device* device);

    /* 0x00 */ nn::util::BinPtrToString mName;
    /* 0x08 */ u8 _08[0x08];
    /* 0x10 */ ResShadingModel* mShadingModels;
    /* 0x18 */ u8 _18[0x20];
    /* 0x38 */ u16 mShadingModelNum;
    /* 0x3a */ u16 mFlags;
    /* 0x3c */ u8 _3c[0x4];
};

}  // namespace nn::g3d
