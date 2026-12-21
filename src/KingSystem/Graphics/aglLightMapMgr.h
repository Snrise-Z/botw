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
#include "lght/aglLightMap.h"
#include "utility/aglParameter.h"

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;

namespace env {
class EnvObjMgr;
}  // namespace env

namespace lght {

/// The light map manager. The real class lives in Nintendo's agl library, which is not part of
/// this repository, so only the interface and the fields the decompiled callers need are declared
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

    /// One entry of the light map array: the name the light map parameters refer to it by and the
    /// intensity curve its light is blended with.
    class LUT {
    public:
        agl::utl::Parameter<sead::FixedSafeString<32>> mName;  // 0x00
        agl::utl::ParameterCurve<1u> mIntensity;               // 0x50
    };
    KSYS_CHECK_SIZE_NX150(LUT, 0x100);

    /// The number of LUTs the light map array of the manager holds.
    static constexpr s32 cLUTNum = 0x20;

    /// State bits of the manager the light maps read. The manager itself uses further bits of the
    /// same field to track which of its lists and LUTs have to be updated.
    enum Flag : u16 {
        /// Render the light maps into an array texture even when none of them has sub light maps.
        cFlagForceArrayTexture = 1 << 1,
        /// Every light map renders into its own texture instead of sharing an array texture with
        /// the sub light maps of the light map it belongs to.
        cFlagOwnTexture = 1 << 2,
    };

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
    /// The LUTs the light maps of the manager can be assigned to.
    LUT mLUTs[cLUTNum];  // 0xa38
    u8 _2a38[0x2dc0 - 0x2a38];
    /// The state and the pending update requests of the manager, see Flag.
    u16 mFlags;  // 0x2dc0
    u8 _2dc2[0x3008 - 0x2dc2];
};
KSYS_CHECK_SIZE_NX150(LightMapMgr, 0x3008);

}  // namespace lght

}  // namespace agl
