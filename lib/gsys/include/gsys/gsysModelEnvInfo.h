#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitUtil.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

class G3dResMaterialEx;
class G3dResShapeEx;
class ModelScene;

/// The environment binding of one model draw unit.
///
/// A ModelEnvInfo is built on the stack while a model is bound to a scene and holds the indices
/// that the render unit needs to look up its light map and environment object set.
class ModelEnvInfo {
public:
    ModelEnvInfo();
    virtual ~ModelEnvInfo();

    /// Resolves the light map and environment object set of `material` / `shape` in `scene`.
    void bind(const ModelScene* scene, const G3dResMaterialEx* material,
              const G3dResShapeEx* shape);

    s32 getLightMapIndices() const { return sead::BitUtil::bitCast<s32>(mLightMapIndices); }
    s8 getDiffuseLightMapIndex() const { return mLightMapIndices[0]; }
    s16 getEnvObjSetIndex() const { return mEnvObjSetIndex; }

private:
    /// Packed light map indices, one signed byte per light map type.
    sead::SafeArray<s8, 4> mLightMapIndices;  // 0x08
    s16 mEnvObjSetIndex;                      // 0x0c
};
KSYS_CHECK_SIZE_NX150(ModelEnvInfo, 0x10);

}  // namespace gsys
