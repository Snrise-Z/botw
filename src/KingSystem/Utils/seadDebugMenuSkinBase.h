#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class Viewport;
class Color4f;

class DebugMenuSkinBase {
    SEAD_RTTI_BASE(DebugMenuSkinBase)

public:
    class DrawInstance;

    virtual ~DebugMenuSkinBase() = default;

    virtual void beginDrawImage(DrawInstance* instance, const Viewport* viewport) = 0;
    virtual void endDrawImage(DrawInstance* instance) = 0;
    virtual void drawBackground(DrawInstance* instance, const Vector3f& pos,
                                const Vector2f& size) = 0;
    virtual void drawTitleBackground(DrawInstance* instance, const Vector3f& pos,
                                     const Vector2f& size) = 0;
    virtual void drawItemBackground(DrawInstance* instance, const Vector3f& pos,
                                    const Vector2f& size) = 0;
    virtual void drawScrollBar(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                               f32 offset, f32 length) = 0;
    virtual void drawQuad(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                          const Color4f& color0, const Color4f& color1, bool transparent) = 0;
    virtual void beginDrawText(DrawInstance* instance, const Viewport* viewport) = 0;
    virtual void endDrawText(DrawInstance* instance) = 0;
    virtual void drawTitleText(DrawInstance* instance, const Vector3f& pos,
                               const SafeStringBase<char>& text) = 0;
    virtual void drawItemText(DrawInstance* instance, const Vector3f& pos,
                              const SafeStringBase<char>& text) = 0;
    virtual void drawCursorText(DrawInstance* instance, const Vector3f& pos) = 0;
    virtual void drawFolderText(DrawInstance* instance, const Vector3f& pos, bool folder) = 0;
    virtual void drawText(DrawInstance* instance, const Vector3f& pos,
                          const SafeStringBase<char>& text, const Color4f& color) = 0;
    virtual f32 getLineHeight() = 0;
    virtual f32 getFontWidth() = 0;
};

}  // namespace sead
