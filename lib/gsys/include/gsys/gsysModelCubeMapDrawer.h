#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Color4f;
class LookAtCamera;
}  // namespace sead

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelResource;

class ModelCubeMapDrawer {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        ModelResource* mModelResource;  // 0x8
        u32 mMaxModelNum;               // 0x10
        u32 mMaxRenderUnitNum;          // 0x14
    };

    /// Draws the environment cube map of the given view from \a camera, clearing it with \a color.
    void draw(agl::DrawContext* draw_context, s32 view_index, const sead::LookAtCamera* camera,
              const sead::Color4f& color);

    // TODO: the rest of this class has not been decompiled yet.
};

}  // namespace gsys
