#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <environment/aglEnvObjBuffer.h>
#include <environment/aglEnvObjSet.h>
#include <math/seadMatrix.h>
#include <utility/aglParameterIO.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglTextureData.h"

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;

namespace env {
class EnvObjMgr;
}  // namespace env

namespace lght {

/// One light map of the light map manager. The real class lives in Nintendo's agl library, so
/// only the fields used by the decompiled callers are declared here.
class LightMap {
public:
    /// Returns the light map index the sub entry \a index maps to. Entry 0 is the light map
    /// itself, the higher entries address its sub light maps.
    s32 getIndex(s32 index) const;

    /// Adds \a obj to the environment objects whose light is baked into the light map. A light
    /// map is an environment object set, which the class does not model as a base yet.
    bool pushBack(agl::env::EnvObj* obj) {
        return reinterpret_cast<agl::env::EnvObjSet*>(this)->pushBack(obj);
    }

    u8 _00[0xa8];
    /// The name of the light map.
    sead::SafeString mName;  // 0xa8
    u8 _b8[0x178 - 0xb8];
    /// The light map this one is grouped under; null when the light map is a root.
    LightMap* mParent;  // 0x178
    u8 _180[0x190 - 0x180];
    /// The light map texture of this light map.
    TextureSampler mTextureSampler;  // 0x190
    TextureData mTextureData;        // 0x300
    u8 mFlags;                       // 0x428
    u8 mLightMapIndex;               // 0x429
    u8 _42a[0x7c8 - 0x42a];
    /// The sub light maps of this light map.
    sead::PtrArray<LightMap> mSubLightMaps;  // 0x7c8
    u8 _7d8[0x828 - 0x7d8];                  // 0x7d8
    /// Set once the light map has been configured.
    bool mIsValid;           // 0x828
    u8 _829[0x968 - 0x829];  // 0x829
    /// The kind of the light map: 0 front only, 1 front and back, 2 cube map.
    u32 mType;               // 0x968
    u8 _96c[0xa30 - 0x96c];  // 0x96c
};
KSYS_CHECK_SIZE_NX150(LightMap, 0xa30);

inline s32 LightMap::getIndex(s32 index) const {
    if (index == 0)
        return mLightMapIndex;
    return mSubLightMaps[index - 1]->mLightMapIndex;
}

/// The light map manager. The real class lives in Nintendo's agl library, which is not part of
/// this repository, so only the interface and the size the decompiled callers need are declared
/// here.
class LightMapMgr : public agl::utl::IParameterIO {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        u32 mNumViews;            // 0x08
        u32 mLightMapSizeSphere;  // 0x0c
        u32 mLightMapCube;        // 0x10
        u32 mLightMapTotalNum;    // 0x14
        u32 mMaxLightMapObjNum;   // 0x18
        u32 _1c;                  // 0x1c
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x20);

    LightMapMgr();

    void initialize(const agl::env::EnvObjBuffer::AllocateArg& arg, const CreateArg& create_arg,
                    agl::env::EnvObjMgr* env_obj_mgr, sead::Heap* heap);
    void update();
    void updateGPU() const;
    void updateViewGPU(s32 view_index, bool force, const sead::Matrix34f& view_mtx) const;
    void draw(agl::DrawContext* draw_context, s32 view_index, bool force) const;

    /// Returns the light map index of the light map named \a name, or -1 when there is none.
    s32 searchIndex(const sead::SafeString& name) const;

    /// The first 8 bytes of the manager's own fields, which the decompiled callers do not use.
    u8 _1d0[0x1d8 - 0x1d0];
    /// The light maps the manager owns.
    sead::Buffer<LightMap> mLightMaps;  // 0x1d8
    u8 _1e8[0x8c8 - 0x1e8];
    /// The light map texture the light maps of the manager are rendered from.
    TextureSampler mTextureSampler;  // 0x8c8
    u8 _a38[0x3008 - 0xa38];
};
KSYS_CHECK_SIZE_NX150(LightMapMgr, 0x3008);

}  // namespace lght

}  // namespace agl
