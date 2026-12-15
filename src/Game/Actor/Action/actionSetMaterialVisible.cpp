#include "Game/Actor/Action/actionSetMaterialVisible.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SetMaterialVisible::SetMaterialVisible(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetMaterialVisible::~SetMaterialVisible() = default;

bool SetMaterialVisible::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the material-index extraction and the material-visible flag load are scheduled a
// few instructions later, and the virtual call's function pointer uses a different register;
// instruction scheduling and register allocation only.
bool SetMaterialVisible::oneShot_() {
    if (auto* actor = getActor()) {
        if (auto* model = actor->getModel()) {
            const gsys::MaterialAccessKey key = model->searchMaterial(mMaterialName_d);
            if (key.isValid()) {
                model->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(
                    key.material_index, *mIsVisible_s);
                return true;
            }
        }
    }

    return false;
}

void SetMaterialVisible::loadParams_() {
    getStaticParam(&mIsVisible_s, "IsVisible");
    getDynamicParam(&mMaterialName_d, "MaterialName");
}

}  // namespace uking::action
