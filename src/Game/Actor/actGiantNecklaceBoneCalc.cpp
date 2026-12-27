#include "Game/Actor/actGiantNecklaceBoneCalc.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadBitUtil.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

// NON_MATCHING: The compiler tests the two halves of the root key separately and lays out
// the bone and model axis extraction paths in the opposite order. The slot loop matches.
void GiantNecklaceBoneCalc::calc(ksys::act::Actor* actor) {
    auto* model = actor->getModel();
    if (!model)
        return;

    auto get_world_matrix = [model](sead::Matrix34f* mtx, const gsys::BoneAccessKey& key) {
        const auto* unit = model->getUnits().unsafeAt(key.model_unit_index)->mModelUnit;
        unit->getBoneWorldMatrix(mtx, key.bone_index);
    };

    sead::Vector3f forward, up;
    auto set_axes = [&](const sead::Matrix34f& mtx) {
        mtx.getBase(forward, 2);
        forward.normalize();
        mtx.getBase(up, 1);
        up.normalize();
    };
    const auto root = sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone("Root"));
    if (root.isValid()) {
        sead::Matrix34f root_mtx;
        get_world_matrix(&root_mtx, root);
        set_axes(root_mtx);
    } else {
        set_axes(model->getMatrix());
    }

    for (const auto& pair : mBoneHandles) {
        const auto& slot = pair[0].getKey();
        const auto& child = pair[1].getKey();
        if (!slot.isValid() || !child.isValid())
            continue;

        sead::Matrix34f slot_mtx, child_mtx;
        get_world_matrix(&slot_mtx, slot);
        get_world_matrix(&child_mtx, child);
        const auto pos = slot_mtx.getTranslation();
        auto dir = child_mtx.getTranslation();
        dir -= pos;
        const f32 length = dir.normalize();
        sead::Matrix34f result;
        if (sead::Mathf::equalsEpsilon(length, 0.0f, 100.0f * sead::Mathf::epsilon())) {
            result = slot_mtx;
        } else if (sead::Mathf::equalsEpsilon(dir.dot(forward), 0.0f)) {
            if (forward == sead::Vector3f::ey)
                ksys::util::makeDirMtx(result, dir, up, pos, false);
            else
                ksys::util::makeDirMtx(result, dir, sead::Vector3f::ey, pos, false);
        } else {
            ksys::util::makeDirMtx(result, dir, forward, pos, false);
        }
        model->setBoneWorldMatrix(slot, result);
    }
}

}  // namespace uking::act
