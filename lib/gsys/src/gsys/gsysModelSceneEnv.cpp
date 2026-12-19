#include <gsys/gsysModelSceneEnv.h>

#include <codec/seadHashCRC32.h>
#include <environment/aglCubeMapMgr.h>
#include <environment/aglEnvObj.h>
#include <environment/aglEnvObjMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <postfx/aglBloom.h>
#include <postfx/aglDepthOfField.h>
#include <prim/seadMemUtil.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneGI.h"

namespace gsys {

// NON_MATCHING: the label object's virtual name getter is in vtable slot 3 in the original but in
// slot 1 in our build, whose sead::hostio base declares two fewer virtuals; the rest of the
// function is identical.
const char* ModelSceneEnv::AreaEnvGetter::getLabel(u32 type) const {
    switch (type) {
    case 0:
        return mLabelParams[cTypeBloom]->getName();
    case 1:
        return mLabelParams[cTypeDof]->getName();
    case 2:
        return mLabelParams[cTypeEnvObjSet]->getName();
    case 3:
        return mLabelParams[cTypeLightMap]->getName();
    case 4:
        return mLabelParams[cTypeEnvMap]->getName();
    default:
        return "";
    }
}

bool ModelSceneEnv::AreaEnvGetter::isComposite(u32 type) const {
    switch (type) {
    case 0:
    case 1:
    case 4:
        return false;
    case 2:
    case 3:
        return true;
    default:
        return false;
    }
}

bool ModelSceneEnv::AreaEnvGetter::isViewDependence(u32 type) const {
    switch (type) {
    case 0:
    case 1:
    case 2:
        return true;
    case 3:
    case 4:
        return false;
    default:
        return false;
    }
}

bool ModelSceneEnv::AreaEnvGetter::checkCompositeState(u32 type, u32 index) const {
    if (type == 3)
        return mEnv->mModelScene->mGI.mLightMapMgr->mLightMaps[index].mSubLightMaps.size() > 0;
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets().size() > static_cast<s32>(index);
    return false;
}

bool ModelSceneEnv::AreaEnvGetter::checkCompositeState(u32 type, u32 index, u32 state) const {
    if (type == 3) {
        const agl::lght::LightMap& light_map =
            mEnv->mModelScene->mGI.mLightMapMgr->mLightMaps[index];
        if (light_map.mSubLightMaps.size() < 1)
            return false;
        if (state == 0)
            return true;
        return light_map.mSubLightMaps.size() > static_cast<s32>(state - 1);
    }
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets().size() > static_cast<s32>(state);
    return false;
}

s32 ModelSceneEnv::AreaEnvGetter::getIndividualNum(u32 type) const {
    switch (type) {
    case 0:
        return mEnv->mModelScene->mEnvObjMgr.getObjectNum(agl::pfx::BloomObj::sTypeInfo->id);
    case 1:
        return mEnv->mModelScene->mEnvObjMgr.getObjectNum(agl::pfx::DepthOfFieldObj::sTypeInfo->id);
    case 4:
        return mEnv->mModelScene->mGI.getCubeMapMgr() ?
                   mEnv->mModelScene->mGI.getCubeMapMgr()->getUnitNum() :
                   0;
    default:
        return 0;
    }
}

// NON_MATCHING: our build keeps the scene GI reference in a different callee-saved register; the
// lookup and the returned key are identical.
s32 ModelSceneEnv::AreaEnvGetter::getIndividualKey(u32 type, u32 index) const {
    if (type != 4)
        return static_cast<s32>(index);

    gsys::ModelSceneGI& gi = mEnv->mModelScene->mGI;
    if (!gi.getCubeMapMgr())
        return static_cast<s32>(index);
    return gi.getCubeMapMgr()->getUnitIndex(gi.getCubeMapMgr()->getUnit(index));
}

// NON_MATCHING: our build keeps the searched name and the scene GI reference in different
// callee-saved registers; the lookups and the returned keys are identical.
s32 ModelSceneEnv::AreaEnvGetter::getIndividualKey(u32 type, const sead::SafeString& name) const {
    if (type == 0) {
        if (name.isEmpty())
            return -1;
        return mEnv->mModelScene->mEnvObjMgr.searchTypeIndex(agl::pfx::BloomObj::sTypeInfo->id,
                                                             name);
    }

    if (type == 1) {
        if (name.isEmpty())
            return -1;
        return mEnv->mModelScene->mEnvObjMgr.searchTypeIndex(
            agl::pfx::DepthOfFieldObj::sTypeInfo->id, name);
    }

    if (type != 4)
        return -1;
    if (name.isEmpty())
        return -1;
    const agl::env::CubeMapMgr* mgr = mEnv->mModelScene->mGI.getCubeMapMgr();
    if (!mgr)
        return -1;
    return mgr->searchUnitIndex(name);
}

// NON_MATCHING: our build narrows the environment object type id differently and keeps the scene
// GI and the dynamically cast object in different callee-saved registers; the object lookup, the
// RTTI check and the returned names are identical.
const char* ModelSceneEnv::AreaEnvGetter::getIndividualKeyToName(u32 type, u32 index) const {
    if (type == 0) {
        agl::env::EnvObj* obj =
            mEnv->mModelScene->mEnvObjMgr.getObject(agl::pfx::BloomObj::sTypeInfo->id, index);
        return sead::DynamicCast<agl::pfx::BloomObj>(obj)->getEnvObjName().cstr();
    }

    if (type == 1) {
        agl::env::EnvObj* obj = mEnv->mModelScene->mEnvObjMgr.getObject(
            agl::pfx::DepthOfFieldObj::sTypeInfo->id, index);
        return sead::DynamicCast<agl::pfx::DepthOfFieldObj>(obj)->getEnvObjName().cstr();
    }

    if (type != 4)
        return "";
    if (!mEnv->mModelScene->mGI.getCubeMapMgr())
        return "";
    return mEnv->mModelScene->mGI.getCubeMapMgr()->getUnitName(
        mEnv->mModelScene->mGI.getCubeMapMgr()->getUnit(index));
}

// NON_MATCHING: our build keeps the light map traversal count in 32-bit registers where the
// original uses 64-bit ones; the number of composite light maps is identical.
s32 ModelSceneEnv::AreaEnvGetter::getPrincipalNum(u32 type) const {
    if (type == 3) {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        if (!mgr)
            return 0;

        s32 count = 0;
        const agl::lght::LightMap* light_map = mgr->mLightMaps.getBufferPtr();
        const u32 num = mgr->mLightMaps.size();
        for (u32 i = 0; i != num; ++i, ++light_map) {
            if (light_map->mSubLightMaps.size() > 0)
                ++count;
        }
        return count;
    }
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets().size();
    return 0;
}

// NON_MATCHING: our build materialises the -1 result after the loop into a register before the
// loop and returns it through an extra block, instead of sharing the -1 return of the other cases;
// the loop and the values are identical.
s32 ModelSceneEnv::AreaEnvGetter::getPrincipalKey(u32 type, u32 index) const {
    switch (type) {
    case 2:
        return static_cast<s32>(index);
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const u32 num = mgr->mLightMaps.size();
        if (num == 0)
            return -1;

        const agl::lght::LightMap* light_map = mgr->mLightMaps.getBufferPtr();
        s32 count = 0;
        for (u32 i = 0; i != num; ++i, ++light_map) {
            if (light_map->mSubLightMaps.size() > 0) {
                if (count == static_cast<s32>(index))
                    return static_cast<s32>(i);
                ++count;
            }
        }
        return -1;
    }
    default:
        return -1;
    }
}

s32 ModelSceneEnv::AreaEnvGetter::getPrincipalKey(u32 type, const sead::SafeString& name) const {
    switch (type) {
    case 3:
        if (name.isEmpty())
            return -1;
        return mEnv->mModelScene->mGI.mLightMapMgr->searchIndex(name);
    case 2: {
        if (name.isEmpty())
            return -1;

        const agl::env::EnvObjSetMgr& mgr = mEnv->mModelScene->mEnvObjSetMgr;
        const agl::env::EnvObjSet* set = mgr.searchEnvObjSet(name);
        return set ? mgr.searchEnvObjSetIndex(set) : -1;
    }
    default:
        return -1;
    }
}

// NON_MATCHING: our build folds the light map name's member offset into a pre-indexed load instead
// of computing the address separately; the returned names are identical.
const char* ModelSceneEnv::AreaEnvGetter::getPrincipalKeyToName(u32 type, u32 index) const {
    if (type == 3) {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const agl::lght::LightMap* light_map = nullptr;
        if (index != static_cast<u32>(-1))
            light_map = &mgr->mLightMaps[index];
        return light_map->mName.cstr();
    }
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets()[index]->getName().cstr();
    return "";
}

s32 ModelSceneEnv::AreaEnvGetter::getAccessoryNum(u32 type, u32 index) const {
    if (type == 3)
        return mEnv->mModelScene->mGI.mLightMapMgr->mLightMaps[index].mSubLightMaps.size() + 1;
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets().size();
    return 0;
}

s32 ModelSceneEnv::AreaEnvGetter::getAccessoryKey(u32 type, u32 index, u32 sub_index) const {
    switch (type) {
    case 2:
    case 3:
        return static_cast<s32>(sub_index);
    default:
        return -1;
    }
}

// NON_MATCHING: the light map name members are sead::SafeStrings whose virtual termination
// method sits in a different vtable slot in our build and one name load is folded differently;
// the values and control flow are the same.
s32 ModelSceneEnv::AreaEnvGetter::getAccessoryKey(u32 type, u32 index,
                                                  const sead::SafeString& name) const {
    switch (type) {
    case 3: {
        if (name.isEmpty())
            return -1;

        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const agl::lght::LightMap* light_map = nullptr;
        if (index != static_cast<u32>(-1))
            light_map = &mgr->mLightMaps[index];
        if (light_map->mSubLightMaps.size() < 1)
            return -1;

        if (light_map->mName == name)
            return 0;

        for (s32 i = 0; i < light_map->mSubLightMaps.size(); ++i) {
            if (light_map->mSubLightMaps[i]->mName == name)
                return i + 1;
        }
        return -1;
    }
    case 2: {
        if (name.isEmpty())
            return -1;

        const agl::env::EnvObjSetMgr& mgr = mEnv->mModelScene->mEnvObjSetMgr;
        const agl::env::EnvObjSet* set = mgr.searchEnvObjSet(name);
        return set ? mgr.searchEnvObjSetIndex(set) : -1;
    }
    default:
        return -1;
    }
}

// NON_MATCHING: our build folds the light map name's member offset into a pre-indexed load and
// keeps the selected object in a different register; the returned names are identical.
const char* ModelSceneEnv::AreaEnvGetter::getAccessoryKeyToName(u32 type, u32 index,
                                                                u32 sub_index) const {
    if (type == 3) {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const agl::lght::LightMap* light_map = nullptr;
        if (index != static_cast<u32>(-1))
            light_map = &mgr->mLightMaps[index];
        if (sub_index == 0)
            return light_map->mName.cstr();
        return light_map->mSubLightMaps[sub_index - 1]->mName.cstr();
    }
    if (type == 2)
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSets()[sub_index]->getName().cstr();
    return "";
}

void ModelSceneEnv::PartsSet::interpolate(const Parts*, const Parts*, f32) const {}

void ModelSceneEnv::PartsSet::preprocess() const {}

void ModelSceneEnv::PartsSet::postprocess() const {}

void ModelSceneEnv::PartsSet::prepareBinary() const {}

void ModelSceneEnv::PartsSet::releaseBinary() const {}

void ModelSceneEnv::PartsSet::setup(const Parts*, const sead::SafeString&) const {}

bool ModelSceneEnv::PartsSet::save(sead::BufferedSafeString*, const Parts*,
                                   const sead::SafeString&) const {
    return false;
}

ModelSceneEnv::PartsSet::~PartsSet() = default;

ModelSceneEnv::PartsSetUserBin::~PartsSetUserBin() = default;

void ModelSceneEnv::PartsSetUserBin::setExtension(const sead::SafeString& extension) {
    mExtension.copy(extension);
    mBinName.format("b%s", extension.cstr());
    mExtensionHash = sead::HashCRC32::calcStringHash(mExtension.cstr());
    mBinNameHash = sead::HashCRC32::calcStringHash(mBinName.cstr());
}

ModelSceneEnv::PartsSetUserStr::~PartsSetUserStr() = default;

}  // namespace gsys
