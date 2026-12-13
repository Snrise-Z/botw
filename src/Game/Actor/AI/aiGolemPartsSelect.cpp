#include "Game/Actor/AI/aiGolemPartsSelect.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GolemPartsSelect::GolemPartsSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GolemPartsSelect::~GolemPartsSelect() = default;

bool GolemPartsSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool GolemPartsSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool GolemPartsSelect::isMaterialVisible(const gsys::MaterialAccessKeyEx& handle) const {
    auto* model = getActor()->getModel();
    if (!model)
        return true;

    const auto& key = handle.getKey();
    if (!key.isValid())
        return true;

    return model->getUnits()[key.model_unit_index]->mModelUnit->isMaterialVisible(
        key.material_index);
}

bool GolemPartsSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: identical logic. The compiler lays the four arm-part branches out in a different
// order and rematerialises the second model material name instead of keeping it live.
void GolemPartsSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* model = getActor()->getModel();
    mArmLModelAccessKey.search(model, mArmLModelMatrialName_s);
    mArmRModelAccessKey.search(model, mArmRModelMatrialName_s);

    const bool hasLeft = isMaterialVisible(mArmLModelAccessKey);
    const bool hasRight = isMaterialVisible(mArmRModelAccessKey);

    if (hasLeft) {
        if (hasRight)
            changeChild("両腕有", params);
        else
            changeChild("左腕のみ", params);
    } else {
        if (hasRight)
            changeChild("右腕のみ", params);
        else
            changeChild("腕なし", params);
    }
}

void GolemPartsSelect::changeTo(const char* name) {
    sead::SafeString name_str(name);
    if (!isCurrentChild(name_str))
        changeChild(name_str.cstr(), nullptr);
}

// NON_MATCHING: identical logic. The compiler orders the four arm-part branches differently and
// places the last "no arms" branch after the return block.
void GolemPartsSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;
    if (!child->isChangeable())
        return;

    const bool hasLeft = isMaterialVisible(mArmLModelAccessKey);
    const bool hasRight = isMaterialVisible(mArmRModelAccessKey);

    if (hasLeft) {
        if (hasRight)
            changeTo("両腕有");
        else
            changeTo("左腕のみ");
    } else {
        if (hasRight)
            changeTo("右腕のみ");
        else
            changeTo("腕なし");
    }
}

void GolemPartsSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolemPartsSelect::loadParams_() {
    getStaticParam(&mArmRModelMatrialName_s, "ArmRModelMatrialName");
    getStaticParam(&mArmLModelMatrialName_s, "ArmLModelMatrialName");
}

}  // namespace uking::ai
