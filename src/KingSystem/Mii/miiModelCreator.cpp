#include "KingSystem/Mii/miiModelCreator.h"

#include <cstring>
#include <heap/seadHeap.h>
#include <nn/g3d/g3d_ResShaderArchive.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/Mii/miiNetfp.h"
#include "KingSystem/Mii/miiUMii.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::mii {

sead::SafeArray<sead::SafeString, 4> s_rot_labels{{
    "肩(Clavicle_L/R)",
    "腕(Arm_1_L/R)",
    "脚(Leg_1_L/R:X)",
    "股(Leg_1_L/R:Y)",
}};

namespace {

sead::SafeArray<sead::SafeString, 8> s_actorNamesType1{{
    "Npc_Road_008",
    "Npc_Road_009",
    "Npc_Road_010",
    "Npc_Road_013",
    "Npc_Road_016",
    "Npc_Road_018",
    "Npc_Road_022",
    "Npc_Road_045",
}};

sead::SafeArray<sead::SafeString, 27> s_actorNamesType0{{
    "Npc_Road_001", "Npc_Road_002", "Npc_Road_003", "Npc_Road_004", "Npc_Road_005", "Npc_Road_006",
    "Npc_Road_014", "Npc_Road_015", "Npc_Road_017", "Npc_Road_019", "Npc_Road_020", "Npc_Road_021",
    "Npc_Road_023", "Npc_Road_024", "Npc_Road_025", "Npc_Road_026", "Npc_Road_027", "Npc_Road_030",
    "Npc_Road_031", "Npc_Road_033", "Npc_Road_034", "Npc_Road_035", "Npc_Road_036", "Npc_Road_037",
    "Npc_Road_040", "Npc_Road_041", "Npc_Road_044",
}};

/// Name of the beard base bone, used as a fallback for the face model unit.
sead::SafeString s_beardBaseBoneName{"Beard_Base"};

}  // namespace

ModelCreator::~ModelCreator() {
    if (mModelHandle.requestedLoad())
        mModelHandle.unloadAndResetUnitDeferredUnload();

    delete mNetfp;

    if (mConstructionInfoHandle.requestedLoad())
        mConstructionInfoHandle.unloadAndResetUnitDeferredUnload();

    if (mConstructionInfo)
        delete mConstructionInfo;
}

SEAD_SINGLETON_DISPOSER_IMPL(ModelCreator)

void ModelCreator::init(sead::Heap* heap) {
    loadUMiiConstructionInfo(heap);
    loadUmiiBnetfp(heap);
    mPath.mIsEnabled = false;
}

void ModelCreator::stubbed() {}

void ModelCreator::loadUMiiConstructionInfo(sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "neModelCreator";
    request.mLoadCompressed = false;

    sead::FormatFixedSafeString<128> path("Mii/UMiiConstructionInfo.byml");
    auto* resource =
        sead::DynamicCast<sead::DirectResource>(mConstructionInfoHandle.load(path, &request));
    mConstructionInfo = new (heap) al::ByamlIter(resource->getRawData());
}

void ModelCreator::loadUmiiBnetfp(sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "neModelCreator";

    sead::FormatFixedSafeString<128> path("Mii/umii.bnetfp");
    auto* resource = sead::DynamicCast<sead::DirectResource>(mModelHandle.load(path, &request));
    mNetfp = new (heap) Netfp();
    mNetfp->initParamsAndLoadArchive(resource->getRawData(), heap);
}

// NON_MATCHING: the actor name tables are fields of an enclosing static object in the original, so
// the page-relative addends used to address them differ; the instruction sequence is otherwise
// identical (static data layout only).
const sead::SafeString& ModelCreator::getActorName(const Arg& arg) const {
    if (arg.type == 0)
        return s_actorNamesType0[sead::GlobalRandom::instance()->getU32(s_actorNamesType0.size())];

    if (arg.type == 1)
        return s_actorNamesType1[sead::GlobalRandom::instance()->getU32(s_actorNamesType1.size())];

    return sead::SafeString::cEmptyString;
}

gsys::Model* ModelCreator::createUmiiModel(UMii* umii, const sead::SafeString& name,
                                           gsys::ModelResource** resources,
                                           const gsys::Model::CreateArg& create_arg,
                                           sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                           sead::Heap* heap) {
    switch (umii->getBody().race.ref()) {
    case 0:
        return createUmiiModelRace0(umii, name, resources, create_arg, out, heap);
    case 1:
        return createUmiiModelRace1(umii, name, resources, create_arg, out, heap);
    case 2:
        return createUmiiModelRace2(umii, name, resources, create_arg, out, heap);
    case 3:
        return createUmiiModelRace3(umii, name, resources, create_arg, out, heap);
    case 4:
        return createUmiiModelRace4(umii, name, resources, create_arg, out, heap);
    case 5:
        return createUmiiModelRace5(umii, name, resources, create_arg, out, heap);
    case 6:
        return createUmiiModelRace6(umii, name, resources, create_arg, out, heap);
    default:
        return nullptr;
    }
}

// NON_MATCHING: the bone name selection is register-allocated differently: the original keeps the
// created unit in a different register and reloads the beard base name address from a stack slot
// instead of selecting it inline. The control flow, the shading models and the binding flags are
// identical.
gsys::Model* ModelCreator::createUmiiModelRace0(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 9; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName0(shading_name, i, *umii);

        if (!resources[i]) {
            if (i < 3) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        if (i > 0) {
            bool flag = false;
            const sead::SafeString* bone_name = &s_boneNamesRace0[i];
            if (i == 1 || i == 3 || i == 7 || i == 8) {
                flag = true;
            } else if (i == 5) {
                flag = true;
                if (umii->getFace().beard.mustache.ref() == 5)
                    bone_name = &s_beardBaseBoneName;
            }

            alignas(8) int bone_index = model->searchBone(*bone_name);
            model->bindModelToBone(unit, &bone_index, flag);
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace1(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 4; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName1(shading_name, i, *umii);

        if (!resources[i]) {
            if (i < 2) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        if (i >= 1) {
            alignas(8) int bone_index = model->searchBone(s_boneNamesRace1[i]);
            model->bindModelToBone(unit, &bone_index, false);
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace2(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 3; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName2(shading_name, i, *umii);

        if (!resources[i]) {
            if (i == 0) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        if (i >= 1) {
            alignas(8) int bone_index = model->searchBone(s_boneNamesRace2[i]);
            model->bindModelToBone(unit, &bone_index, false);
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace3(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 1; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName3(shading_name, i, *umii);

        if (!resources[i]) {
            if (i == 0) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace4(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 4; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName4(shading_name, i, *umii);

        if (!resources[i]) {
            if (i == 0) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            if (umii->getAge() != UMii::Personal::Age_OldAdult && umii->getBody().type.ref() == 0 &&
                i < 2) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        if (i >= 1) {
            alignas(8) int bone_index = model->searchBone(s_boneNamesRace4[i]);
            model->bindModelToBone(unit, &bone_index, false);
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace5(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 1; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName5(shading_name, i, *umii);

        if (!resources[i]) {
            if (i == 0) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }
    }

    return model;
}

gsys::Model* ModelCreator::createUmiiModelRace6(UMii* umii, const sead::SafeString& name,
                                                gsys::ModelResource** resources,
                                                gsys::Model::CreateArg create_arg,
                                                sead::SafeArray<gsys::ModelUnit*, 9>& out,
                                                sead::Heap* heap) {
    memset(out.getBufferPtr(), 0, out.getByteSize());

    gsys::Model* model = gsys::Model::create_(name, create_arg, heap);
    model = gsys::Model::postCreateModel_(model, nullptr, heap, true);
    if (!model)
        return nullptr;

    for (s32 i = 0; i < 1; ++i) {
        sead::FixedSafeString<64> shading_name;
        makeShadingModelName6(shading_name, i, *umii);

        if (!resources[i]) {
            if (i == 0) {
                gsys::Model::destroy(model);
                return nullptr;
            }
            continue;
        }

        if (!resources[i]->getShaderArchive()->FindShadingModel(shading_name.cstr())) {
            gsys::Model::destroy(model);
            return nullptr;
        }

        gsys::ModelUnit* unit =
            gsys::Model::createModelUnit_(model, resources[i], shading_name, heap, nullptr);
        out[i] = unit;
        if (!unit) {
            gsys::Model::destroy(model);
            return nullptr;
        }
    }

    return model;
}

}  // namespace ksys::mii
