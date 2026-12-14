#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObjBuffer.h>
#include <math/seadMatrix.h>

#include "KingSystem/Utils/Types.h"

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
/// this repository, so only the interface and the size the decompiled callers need are declared
/// here.
class LightMapMgr {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

    private:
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

private:
    u8 _0[0x3008];  // 0x000
};
KSYS_CHECK_SIZE_NX150(LightMapMgr, 0x3008);

}  // namespace lght

}  // namespace agl
