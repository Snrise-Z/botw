#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act::ai {

/// A behaviour that shows a constant string on a debug string board.
class ShowConstStringBoard : public Behavior {
    SEAD_RTTI_OVERRIDE(ShowConstStringBoard, Behavior)
public:
    explicit ShowConstStringBoard(const InitArg& arg);
    ~ShowConstStringBoard() override;

    void loadParams() override;

private:
    /// Argument of the string board call that loadParams() makes. The string board API is
    /// stubbed out in release builds, so only the argument setup is left in the original code.
    struct MsgStub {
        sead::SafeString msg;
        u64 unused{};
    };

    // Parameters, loaded from the AI definition by loadParams().
    const f32* mTextScale = nullptr;
    const f32* mBGRotateRadian = nullptr;
    const f32* mBGAlpha = nullptr;
    const f32* mLineAlpha = nullptr;
    sead::SafeString mText;
    const sead::Vector3f* mTextColor = nullptr;
    const sead::Vector3f* mTextShadowOffset = nullptr;
    const sead::Vector3f* mTextShadowColor = nullptr;
    const sead::Vector3f* mBGScale = nullptr;
    const sead::Vector3f* mBGCenterOffset = nullptr;
    const sead::Vector3f* mBGColor = nullptr;
    const sead::Vector3f* mLineColor = nullptr;

    // The data that is handed to the string board. calc() refreshes these members from the
    // parameters above; the board itself is stubbed out in release builds.
    u64 _90 = 0;
    s32 mType = 3;
    sead::SafeString mDebugStatus;
    f32 mFontScale = 1;
    u32 mFlags = 0;
    sead::Color4f mColor20 = sead::Color4f::cBlack;
    sead::Color4f mColor30 = sead::Color4f::cBlack;
    sead::Vector2f mOffset{0, 0};
    sead::Vector2f mSize{1, 1};
    sead::Color4f mColor50 = sead::Color4f::cBlue;
    // Reserved for the stubbed-out debug board: only zero-initialised, never read.
    u64 _f8 = 0;
    u64 _100 = 0;
    u64 _108 = 0;
    sead::Vector3f mPosition{0, 0, 0};
    sead::Color4f mColor84 = sead::Color4f::cBlack;

    // Stubbed in release builds.
    ksys::StringBoard mStringBoard;
};
KSYS_CHECK_SIZE_NX150(ShowConstStringBoard, 0x138);

}  // namespace ksys::act::ai
