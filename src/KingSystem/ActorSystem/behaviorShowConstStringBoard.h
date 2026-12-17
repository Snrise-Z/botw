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

    void enter() override;
    void leave() override;
    void calc() override;
    void loadParams() override;

private:
    /// Argument of the string board call that loadParams() makes. The type of the argument is
    /// unknown: the string board class is a stub in release builds, so only the argument setup
    /// is left in the original code.
    struct StringBoardArg {
        sead::SafeString mText;
        u64 unused = 0;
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

    // Data that is handed to the string board, which is stubbed out in release builds. calc()
    // refreshes the copies below from the parameters above and from the actor's position. The
    // layout matches uking::act::PlayerCreateDebugStub, a copy of the same board data.
    // Word before the board data; only zero-initialised, never read.
    u64 _90 = 0;
    s32 mType = 3;
    sead::SafeString mTextValue;
    f32 mTextScaleValue = 1;
    u32 mFlags = 0;
    sead::Color4f mTextColorValue = sead::Color4f::cBlack;
    sead::Color4f mTextShadowColorValue = sead::Color4f::cBlack;
    sead::Vector2f mTextShadowOffsetValue{0, 0};
    sead::Vector2f mBGScaleValue{1, 1};
    sead::Color4f mBGColorValue = sead::Color4f::cBlue;
    sead::Vector3f mBGCenterOffsetValue{0, 0, 0};
    // Words of the board data that calc() leaves untouched; only zero-initialised, never read.
    u32 _104 = 0;
    u32 _108 = 0;
    f32 mBGRotateRadianValue = 0;
    sead::Vector3f mPosition{0, 0, 0};
    sead::Color4f mLineColorValue = sead::Color4f::cBlack;

    // Stubbed in release builds.
    ksys::StringBoard mStringBoard;
};
KSYS_CHECK_SIZE_NX150(ShowConstStringBoard, 0x138);

}  // namespace ksys::act::ai
