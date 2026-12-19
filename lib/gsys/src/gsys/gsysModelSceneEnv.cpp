#include <gsys/gsysModelSceneEnv.h>

#include <codec/seadHashCRC32.h>
#include <environment/aglCubeMapMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <postfx/aglBloom.h>
#include <postfx/aglDepthOfField.h>
#include <prim/seadMemUtil.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"
#include "gsys/gsysEnvObjBufferFields.h"
#include "gsys/gsysEnvObjSetMgrFields.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneGI.h"

namespace gsys {

namespace {

/// The environment object arrays of the buffer, which agl::env::EnvObjBuffer keeps protected.
const EnvObjBufferFields& getEnvObjBufferFields(const agl::env::EnvObjBuffer* buffer) {
    return *reinterpret_cast<const EnvObjBufferFields*>(buffer);
}

/// The environment object sets of the manager, which agl::env::EnvObjSetMgr keeps private.
const EnvObjSetMgrFields& getEnvObjSetMgrFields(const agl::env::EnvObjSetMgr* mgr) {
    return *reinterpret_cast<const EnvObjSetMgrFields*>(mgr);
}

}  // namespace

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

s32 ModelSceneEnv::AreaEnvGetter::getAccessoryKey(u32 type, u32 index, u32 sub_index) const {
    switch (type) {
    case 2:
    case 3:
        return static_cast<s32>(sub_index);
    default:
        return -1;
    }
}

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

bool ModelSceneEnv::AreaEnvGetter::checkCompositeState(u32 type, u32 index) const {
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        return mgr->mLightMaps[index].mSubLightMaps.size() > 0;
    }
    case 2:
        return static_cast<s32>(index) <
               getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr).mEnvObjSets.size();
    default:
        return false;
    }
}

// NON_MATCHING: the compiler turns the state == 0 test and the submap bounds test into a single
// branchless comparison (test the low bit and a greater-or-equal) instead of branching to the
// true result and then subtracting one; the values returned are identical.
bool ModelSceneEnv::AreaEnvGetter::checkCompositeState(u32 type, u32 index, u32 state) const {
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const s32 num = mgr->mLightMaps[index].mSubLightMaps.size();
        if (num < 1)
            return false;
        if (state == 0)
            return true;
        return num > static_cast<s32>(state) - 1;
    }
    case 2:
        return static_cast<s32>(state) <
               getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr).mEnvObjSets.size();
    default:
        return false;
    }
}

s32 ModelSceneEnv::AreaEnvGetter::getIndividualNum(u32 type) const {
    switch (type) {
    case 0:
        return getEnvObjBufferFields(&mEnv->mModelScene->mEnvObjMgr)
            .mTypeRanges[agl::pfx::BloomObj::sTypeInfo->id]
            .count;
    case 1:
        return getEnvObjBufferFields(&mEnv->mModelScene->mEnvObjMgr)
            .mTypeRanges[agl::pfx::DepthOfFieldObj::sTypeInfo->id]
            .count;
    case 4:
        if (mEnv->mModelScene->mGI.getCubeMapMgr() == nullptr)
            return 0;
        return mEnv->mModelScene->mGI.getCubeMapMgr()->mReservedUnits.size();
    default:
        return 0;
    }
}

s32 ModelSceneEnv::AreaEnvGetter::getIndividualKey(u32 type, u32 index) const {
    switch (type) {
    case 4: {
        ModelSceneGI& gi = mEnv->mModelScene->mGI;
        if (gi.getCubeMapMgr() == nullptr)
            return static_cast<s32>(index);
        agl::env::CubeMapMgr* mgr = gi.getCubeMapMgr();
        agl::env::CubeMapMgr::ReservedUnit* unit = mgr->mReservedUnits.nth(index);
        return gi.getCubeMapMgr()->getUnitIndex(unit);
    }
    default:
        return static_cast<s32>(index);
    }
}

// NON_MATCHING: the compiler sign-extends the environment object type id while it loads it and then
// scales the offset with a plain shift, whereas the original keeps the sign extension in the offset
// computation itself; the type ranges and objects looked up are identical.
const char* ModelSceneEnv::AreaEnvGetter::getIndividualKeyToName(u32 type, u32 index) const {
    agl::env::EnvObj* obj = nullptr;
    switch (type) {
    case 0: {
        if (static_cast<s32>(index) >= 0)
            obj = mEnv->mModelScene->mEnvObjMgr.getObject(agl::pfx::BloomObj::sTypeInfo->id, index);
        obj = sead::DynamicCast<agl::pfx::BloomObj>(obj);
        break;
    }
    case 1: {
        if (static_cast<s32>(index) >= 0)
            obj = mEnv->mModelScene->mEnvObjMgr.getObject(agl::pfx::DepthOfFieldObj::sTypeInfo->id,
                                                          index);
        obj = sead::DynamicCast<agl::pfx::DepthOfFieldObj>(obj);
        break;
    }
    case 4: {
        if (mEnv->mModelScene->mGI.getCubeMapMgr() == nullptr)
            return "";
        agl::env::CubeMapMgr* mgr = mEnv->mModelScene->mGI.getCubeMapMgr();
        return mgr->getUnitName(mEnv->mModelScene->mGI.getCubeMapMgr()->mReservedUnits.nth(index));
    }
    default:
        return "";
    }
    // The environment object of the requested type; the original does not guard against a null
    // object here, as the indices it queries are the ones of the objects of the scene.
    return obj->getEnvObjName().cstr();
}

s32 ModelSceneEnv::AreaEnvGetter::getIndividualKey(u32 type, const sead::SafeString& name) const {
    switch (type) {
    case 0:
        if (name.isEmpty())
            return -1;
        return mEnv->mModelScene->mEnvObjMgr.searchTypeIndex(agl::pfx::BloomObj::sTypeInfo->id,
                                                             name);
    case 1:
        if (name.isEmpty())
            return -1;
        return mEnv->mModelScene->mEnvObjMgr.searchTypeIndex(
            agl::pfx::DepthOfFieldObj::sTypeInfo->id, name);
    case 4:
        if (name.isEmpty())
            return -1;
        if (mEnv->mModelScene->mGI.getCubeMapMgr() == nullptr)
            return -1;
        return mEnv->mModelScene->mGI.getCubeMapMgr()->searchUnitIndex(name);
    default:
        return -1;
    }
}

// NON_MATCHING: the compiler allocates the light map pointer and the loop counter to the opposite
// registers, so the peeled first iteration advances the pointer with a multiply-add instead of a
// plain add; the light maps that are tested and counted are identical.
s32 ModelSceneEnv::AreaEnvGetter::getPrincipalNum(u32 type) const {
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        if (mgr == nullptr)
            return 0;

        const u32 num = mgr->mLightMaps.size();
        if (num == 0)
            return 0;

        s32 count = 0;
        const agl::lght::LightMap* light_map = mgr->mLightMaps.getBufferPtr();
        for (u64 i = 0; i != num; ++i, ++light_map) {
            if (light_map->mSubLightMaps.size() > 0)
                ++count;
        }
        return count;
    }
    case 2:
        return getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr).mEnvObjSets.size();
    default:
        return 0;
    }
}

const char* ModelSceneEnv::AreaEnvGetter::getPrincipalKeyToName(u32 type, u32 index) const {
    const sead::SafeString* name;
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const agl::lght::LightMap* light_map = nullptr;
        if (index != static_cast<u32>(-1))
            light_map = &mgr->mLightMaps[index];
        name = &light_map->mName;
        break;
    }
    case 2: {
        const EnvObjSetMgrFields& fields = getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr);
        const agl::env::EnvObjSet* set = nullptr;
        if (fields.mEnvObjSets.size() > index)
            set = fields.mEnvObjSets[index];
        name = &set->getName();
        break;
    }
    default:
        return "";
    }
    return name->cstr();
}

s32 ModelSceneEnv::AreaEnvGetter::getAccessoryNum(u32 type, u32 index) const {
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        return mgr->mLightMaps[index].mSubLightMaps.size() + 1;
    }
    case 2:
        return getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr).mEnvObjSets.size();
    default:
        return 0;
    }
}

const char* ModelSceneEnv::AreaEnvGetter::getAccessoryKeyToName(u32 type, u32 index,
                                                                u32 sub_index) const {
    const sead::SafeString* name;
    switch (type) {
    case 3: {
        const agl::lght::LightMapMgr* mgr = mEnv->mModelScene->mGI.mLightMapMgr;
        const agl::lght::LightMap* light_map = nullptr;
        if (index != static_cast<u32>(-1))
            light_map = &mgr->mLightMaps[index];

        if (sub_index != 0) {
            if (static_cast<u32>(light_map->mSubLightMaps.size()) > sub_index - 1)
                light_map = light_map->mSubLightMaps[sub_index - 1];
            else
                light_map = nullptr;
        }
        name = &light_map->mName;
        break;
    }
    case 2: {
        const EnvObjSetMgrFields& fields = getEnvObjSetMgrFields(&mEnv->mModelScene->mEnvObjSetMgr);
        const agl::env::EnvObjSet* set = nullptr;
        if (fields.mEnvObjSets.size() > sub_index)
            set = fields.mEnvObjSets[sub_index];
        name = &set->getName();
        break;
    }
    default:
        return "";
    }
    return name->cstr();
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
