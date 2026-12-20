#include "gsys/gsysModelDynamicEnvInfo.h"

#include <g3d/aglShapeObj.h>
#include <lght/aglLocalLightMapObj.h>
#include <nn/g3d/MaterialObj.h>

#include <nn/g3d/g3d_ResMaterialData.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/g3d/g3d_ResShape.h>
#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysLightProbeMgr.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneAreaEnv.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelSharedResource.h"
#include "nn/g3d/MaterialObjData.h"

namespace gsys {

ModelDynamicEnvInfo::ModelDynamicEnvInfo() {
    mLocalLightMapObj = nullptr;
    mReferenceLocalLightMapObj = nullptr;
    // The light probe data and the light map parameters both have to be sent on the first update.
    mFlags = 0x02 | 0x04;
    mLightMapIndex = -1;
}

ModelDynamicEnvInfo::~ModelDynamicEnvInfo() {
    if (mLocalLightMapObj != nullptr)
        delete mLocalLightMapObj;
}

// NON_MATCHING: the library declares agl::lght::LocalLightMapObj::CreateArg::~CreateArg() out of
// line, so the compiler emits a call to that empty destructor after initialize() while the
// original, whose destructor is defined inline in the header, drops the call.
bool ModelDynamicEnvInfo::createLocalLightMapObj(sead::Heap* heap) {
    if (mReferenceLocalLightMapObj == nullptr) {
        agl::lght::LocalLightMapObj* obj = new (heap) agl::lght::LocalLightMapObj();
        agl::lght::LocalLightMapObj::CreateArg arg;
        obj->initialize(arg, heap);
        mLocalLightMapObj = obj;
        mReferenceLocalLightMapObj = obj;
    }

    return true;
}

bool ModelDynamicEnvInfo::setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj,
                                                       bool enabled) {
    // The light map object this model created itself is dropped as soon as another model's light
    // map object is referenced, unless it is that very object.
    if (mLocalLightMapObj != nullptr && mLocalLightMapObj != obj) {
        delete mLocalLightMapObj;
        mLocalLightMapObj = nullptr;
    }

    if (enabled) {
        mReferenceLocalLightMapObj = obj;
        return true;
    }

    return false;
}

// NON_MATCHING: only the register allocation and the basic block ordering differ from the
// original: the compiler keeps the scene pointer and the light map indices in different
// registers and schedules the blocks around the per-instance uniform block differently.
void ModelDynamicEnvInfo::calcWorld(ModelScene* scene, const sead::Vector3f& pos,
                                    bool update_env_info, bool update_light_probe, ModelNW* model,
                                    void* dst) {
    // The per-instance uniform data of the model: element 4 gets the light map of the local model
    // and element 5 the one of the referenced model.
    sead::Vector4f local_light_map(0.0f, 0.0f, 0.0f, 1.0f);
    sead::Vector4f reference_light_map(0.0f, 0.0f, 0.0f, 1.0f);

    f32 blend = 0.0f;
    s32 area_env_index1 = -1;
    s32 area_env_index0 = -1;

    if (update_env_info) {
        ModelSceneAreaEnv& area_env = scene->mAreaEnv;
        if (area_env.mResModel != nullptr && (area_env.mFlags & 0x10000) != 0) {
            ModelSceneAreaEnv::PositionEnv position_env;
            if (area_env.getEnv(&position_env, pos)) {
                const ModelSceneAreaEnv::AreaEnv* first_env =
                    area_env.getAreaEnv(position_env.mAreaEnvIndex0, 0);
                const ModelSceneAreaEnv::AreaEnv* second_env =
                    area_env.getAreaEnv(position_env.mAreaEnvIndex1, 0);
                blend = position_env.mBlend;
                area_env_index0 = first_env->mPrincipalIndex[3];
                area_env_index1 = second_env->mPrincipalIndex[3];
                local_light_map.set(static_cast<f32>(first_env->mPrincipalIndex[3]),
                                    static_cast<f32>(second_env->mPrincipalIndex[3]), blend, 0.0f);
                reference_light_map.set(static_cast<f32>(first_env->mPrincipalIndex[4]),
                                        static_cast<f32>(second_env->mPrincipalIndex[4]), blend,
                                        0.0f);
            } else {
                const ModelSceneAreaEnv::AreaEnv* default_env = area_env.getDefaultAreaEnv(0);
                blend = 0.0f;
                area_env_index1 = -1;
                area_env_index0 = default_env->mPrincipalIndex[3];
            }
        } else {
            area_env_index1 = -1;
            area_env_index0 = -1;
        }

        agl::UniformBlock& instance_ubo = ModelSharedResource::instance()->mInstanceUBO;
        if (dst != nullptr) {
            instance_ubo.setData_(dst, 4, &local_light_map, 0, 1);
            instance_ubo.setData_(dst, 5, &reference_light_map, 0, 1);
        }

        if (model != nullptr) {
            nn::g3d::ModelObj* model_obj = model->getModelObj();
            const auto* model_data =
                reinterpret_cast<const nn::g3d::ResModelData*>(model_obj->GetResource());
            s32 sub_mesh_num = 1;
            if (model_obj->IsShapeBufferSplit())
                sub_mesh_num = model->getViewNum();

            const s32 shape_num = model->getShapeNum();
            if (shape_num >= 1 && sub_mesh_num >= 1) {
                for (s32 i = 0; i < shape_num; ++i) {
                    // The shape object type in this unit is agl's partial model, whose element
                    // size is smaller than the runtime shape array, so the array is indexed
                    // through the model object's accessor.
                    nn::g3d::ShapeObj* shape = model_obj->GetShape(i);
                    if ((model->getMaterialInfo(model_data->mShapes[i].mMaterialIndex).mFlags &
                         1) != 0) {
                        for (s32 j = 0; j < sub_mesh_num; ++j) {
                            void* data = agl::g3d::ShapeObj::Map(shape, j, model->mLodLevelNum & 3);
                            instance_ubo.setData_(data, 4, &local_light_map, 0, 1);
                            instance_ubo.setData_(data, 5, &reference_light_map, 0, 1);
                            agl::g3d::ShapeObj::FlushAndUnmap(shape, j, model->mLodLevelNum & 3);
                        }
                    }
                }
            }

            const s32 material_num = model->getMaterialNum();
            for (s32 i = 0; i < material_num; ++i) {
                if ((model->getMaterialInfo(i).mFlags & 1) == 0)
                    continue;

                const auto* material_data = reinterpret_cast<const nn::g3d::MaterialObjData*>(
                    &model_obj->GetMaterials()[i]);
                const auto* material_ex =
                    static_cast<const G3dResMaterialEx*>(material_data->mResMaterial->mEx);
                const s16 vector_param_index =
                    material_ex->mParamIndices[G3dResMaterialEx::ParamIndex_AreaEnvData0];
                const s16 vector_param_index2 =
                    material_ex->mParamIndices[G3dResMaterialEx::ParamIndex_AreaEnvData1];
                if (vector_param_index != -1)
                    model->setMaterialParamVector4f(i, vector_param_index, local_light_map);
                if (vector_param_index2 != -1)
                    model->setMaterialParamVector4f(i, vector_param_index2, reference_light_map);
            }
        }
    } else {
        area_env_index1 = -1;
        area_env_index0 = -1;
        blend = 0.0f;
    }

    if (mLocalLightMapObj == nullptr)
        return;

    LightProbeMgr* light_probe_mgr = scene->getGI().mLightProbeMgr;
    if (mLightMapIndex != -1) {
        agl::lght::LightMapMgr* light_map_mgr = scene->getGI().mLightMapMgr;
        agl::lght::LightMap& light_map = light_map_mgr->mLightMaps[mLightMapIndex];

        s32 sub_index0 = -1;
        s32 sub_index1 = -1;
        if (area_env_index0 != -1)
            sub_index0 = light_map.getIndex(area_env_index0);
        if (area_env_index1 != -1)
            sub_index1 = light_map.getIndex(area_env_index1);

        if ((sub_index0 & sub_index1) != -1) {
            u32 result = mLocalLightMapObj->setLightMapInfo(0, sub_index0, 0, 1.0f - blend);
            result |= mLocalLightMapObj->setLightMapInfo(1, sub_index1, 0, blend);
            if (sub_index0 != -1)
                result |= (light_map_mgr->mLightMaps[sub_index0].mFlags & 0x20) >> 5;
            if (sub_index1 != -1)
                result |= (light_map_mgr->mLightMaps[sub_index1].mFlags & 0x20) >> 5;
            if ((result & 1) != 0)
                mFlags |= 4;
        } else {
            u32 result;
            if (light_map.mParent == nullptr)
                result = mLocalLightMapObj->setLightMapInfo(0, mLightMapIndex, 0, 1.0f) |
                         ((light_map.mFlags & 0x20) >> 5);
            else
                result = mLocalLightMapObj->setLightMapInfo(0, -1, 0, 0.0f);
            result |= mLocalLightMapObj->setLightMapInfo(1, -1, 0, 0.0f);
            if ((result & 1) != 0)
                mFlags |= 4;
        }

        if (light_probe_mgr != nullptr && update_light_probe) {
            const f32 position_threshold = light_probe_mgr->mPositionUpdateDistanceSq;
            const s32 sh_data_id = light_probe_mgr->getSHDataId();
            // LocalLightMapObj only exposes its position through a const getter.
            sead::Vector3f& light_map_pos =
                const_cast<sead::Vector3f&>(mLocalLightMapObj->getPosition());
            const f32 dx = light_map_pos.x - pos.x;
            const f32 dy = light_map_pos.y - pos.y;
            const f32 dz = light_map_pos.z - pos.z;
            if (position_threshold < dx * dx + dy * dy + dz * dz) {
                mFlags |= 2;
                light_map_pos = pos;
            }
            if (mLocalLightMapObj->updateSHDataId(sh_data_id) || light_probe_mgr->mSHDataDirty)
                mFlags |= 2;
        }

        if ((mFlags & 2) != 0)
            mLocalLightMapObj->setSHInfo(0, 0, 1.0f);
        if ((mFlags & 6) != 0)
            scene->getGI().pushBack(pos, mLocalLightMapObj);
    }

    if ((mFlags & 6) != 0) {
        if (light_probe_mgr != nullptr && (mFlags & 2) != 0) {
            light_probe_mgr->updateObj(mLocalLightMapObj);
            mFlags &= ~2;
        }
        mFlags &= ~4;
        mLocalLightMapObj->setBufferIndex(scene->mEnvToggle);
        mLocalLightMapObj->updateGPU();
    }
}

}  // namespace gsys
