#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
struct ResBoneVisibilityAnimData;
struct ResMaterialAnimData;
}  // namespace nn::g3d

namespace gsys {

/// The material animation type encoded in the suffix of a material animation name, used to group
/// the animations of a ModelResource for separate lookups.
enum class MaterialAnmType {
    Fsp = 0,
    Fcl = 1,
    Fts = 2,
    Ftp = 3,
    Fvb = 4,
    Fvm = 5,
};

/// An extension that wraps a single skeletal, material or bone visibility animation of a
/// ModelResource.
class G3dResAnimationEx {
public:
    G3dResAnimationEx();

    /// Parses the material animation type from the suffix of the animation name and writes the
    /// name without that suffix to `out_name`.
    static bool getMaterialAnmTypeBySuffix(const sead::SafeStringBase<char>& name,
                                           MaterialAnmType* out_type,
                                           sead::BufferedSafeStringBase<char>* out_name);

    void setResAnimation(void* animation) { mResAnimation = animation; }
    /// ModelResource stores bone visibility data for Fvb and material data for the other types.
    const nn::g3d::ResBoneVisibilityAnimData* getBoneVisibilityAnimData() const {
        return static_cast<const nn::g3d::ResBoneVisibilityAnimData*>(mResAnimation);
    }
    const nn::g3d::ResMaterialAnimData* getMaterialAnimData() const {
        return static_cast<const nn::g3d::ResMaterialAnimData*>(mResAnimation);
    }
    void updateNameHash(const sead::SafeStringBase<char>& name);

    /// Collects the names of the textures the material animation shows at `frame`, skipping the
    /// names that are already in `out_names`, and returns the resulting number of names.
    s32 getTextureNameList(f32 frame, const char** out_names, s32 max_count) const;

    /// The name of the wrapped animation.
    const char* getName() const { return mName; }

private:
    void* mResAnimation;  // 0x00
    u32 mNameHash;        // 0x08
    u32 _0c;              // 0x0c
    const char* mName;    // 0x10
};
KSYS_CHECK_SIZE_NX150(G3dResAnimationEx, 0x18);

}  // namespace gsys
