#include "KingSystem/ActorSystem/behaviorShowConstStringBoard.h"

namespace ksys::act::ai {

ShowConstStringBoard::ShowConstStringBoard(const InitArg& arg) : Behavior(arg) {}

ShowConstStringBoard::~ShowConstStringBoard() = default;

void ShowConstStringBoard::loadParams() {
    getF32(&mTextScale, "TextScale");
    getF32(&mBGRotateRadian, "BGRotateRadian");
    getF32(&mBGAlpha, "BGAlpha");
    getF32(&mLineAlpha, "LineAlpha");
    getString(&mText, "Text");
    getVec3Static(&mTextColor, "TextColor");
    getVec3Static(&mTextShadowOffset, "TextShadowOffset");
    getVec3Static(&mTextShadowColor, "TextShadowColor");
    getVec3Static(&mBGScale, "BGScale");
    getVec3Static(&mBGCenterOffset, "BGCenterOffset");
    getVec3Static(&mBGColor, "BGColor");
    getVec3Static(&mLineColor, "LineColor");

    StringBoardArg arg;
    arg.mText = mText;
}

}  // namespace ksys::act::ai
