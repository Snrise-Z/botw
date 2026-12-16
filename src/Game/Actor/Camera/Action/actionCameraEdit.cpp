#include "Game/Actor/Camera/Action/actionCameraEdit.h"

namespace uking::action {

CameraEdit::CameraEdit(const InitArg& arg) : ActionEx(arg) {}

CameraEdit::~CameraEdit() = default;

// NON_MATCHING: EditCamera's trivial member accessors are expanded inline here whereas the
// original calls them, so the destination address is materialised differently and the stores are
// scheduled in a different order. The logic is identical.
void CameraEdit::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();
    if (!actor)
        return;

    if (auto* camera = sead::DynamicCast<uking::act::EditCamera>(actor))
        camera->mPackNames = mPackNames;
}

// NON_MATCHING: same inline-vs-call difference for EditCamera's member accessors as in enter_,
// plus an equivalent but differently scheduled parameter initialisation. The logic is identical.
void CameraEdit::loadParams_() {
    if (!getStaticParam(&mPackNames.normal, "Normal"))
        mPackNames.normal = "DefaultNormal";
    if (!getStaticParam(&mPackNames.lockOn, "LockOn"))
        mPackNames.lockOn = "DefaultLockOn";
    if (!getStaticParam(&mPackNames.wall, "Wall"))
        mPackNames.wall = "DefaultWall";
    if (!getStaticParam(&mPackNames.normalSubject, "NormalSubject"))
        mPackNames.normalSubject = "DefaultNormalSubject";
    if (!getStaticParam(&mPackNames.bow, "Bow"))
        mPackNames.bow = "デフォルト弓カメラ";
    if (!getStaticParam(&mPackNames.bowSquat, "BowSquat"))
        mPackNames.bowSquat = "デフォルト弓屈みカメラ";
    if (!getStaticParam(&mPackNames.bowLockOn, "BowLockOn"))
        mPackNames.bowLockOn = "デフォルト弓注目カメラ";

    if (sead::SafeString(getName()) == sead::SafeString("Default")) {
        if (auto* camera = sead::DynamicCast<uking::act::EditCamera>(getActor()))
            camera->mDefaultPackNames = mPackNames;
    }
}

}  // namespace uking::action
