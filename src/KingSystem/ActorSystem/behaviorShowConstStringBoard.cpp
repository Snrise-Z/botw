#include "KingSystem/ActorSystem/behaviorShowConstStringBoard.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act::ai {

ShowConstStringBoard::ShowConstStringBoard(const InitArg& arg) : Behavior(arg) {}

ShowConstStringBoard::~ShowConstStringBoard() = default;

void ShowConstStringBoard::enter() {}

void ShowConstStringBoard::leave() {}

// NON_MATCHING: the background centre offset is copied member by member in a different order
// (its z component before x and y); the same values are written to the same members.
void ShowConstStringBoard::calc() {
    mLineColorValue = sead::Color4f(mLineColor->x, mLineColor->y, mLineColor->z, *mLineAlpha);
    mBGCenterOffsetValue =
        sead::Vector3f(mBGCenterOffset->x, mBGCenterOffset->y, mBGCenterOffset->z);
    mBGColorValue = sead::Color4f(mBGColor->x, mBGColor->y, mBGColor->z, *mBGAlpha);
    mBGRotateRadianValue = *mBGRotateRadian;
    mBGScaleValue = sead::Vector2f(mBGScale->x, mBGScale->y);
    mType = 0;
    mTextColorValue = sead::Color4f(mTextColor->x, mTextColor->y, mTextColor->z, 1.0f);
    mTextScaleValue = *mTextScale;
    mTextShadowColorValue =
        sead::Color4f(mTextShadowColor->x, mTextShadowColor->y, mTextShadowColor->z, 1.0f);
    mTextShadowOffsetValue = sead::Vector2f(mTextShadowOffset->x, mTextShadowOffset->y);
    getString(&mText, "Text");
    mTextValue = mText;

    const sead::Matrix34f& mtx = mActor->getMtx();
    mPosition.x = mtx.m[0][3];
    mPosition.y = mtx.m[1][3];
    mPosition.z = mtx.m[2][3];
}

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
