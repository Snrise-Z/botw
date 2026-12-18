#include <gsys/gsysModelSceneEnv.h>

#include <codec/seadHashCRC32.h>
#include <environment/aglEnvObjSetMgr.h>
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
            if (light_map->mSubLightMapNum > 0) {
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
// method sits in a different vtable slot in our build, one name load is folded differently and an
// already-guaranteed sub light map bounds check is omitted; the values and control flow are the
// same.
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
        if (light_map->mSubLightMapNum < 1)
            return -1;

        if (light_map->mName == name)
            return 0;

        for (s32 i = 0; i < light_map->mSubLightMapNum; ++i) {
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
