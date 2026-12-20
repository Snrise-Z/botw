#include <gsys/gsysModelSceneEnv.h>

#include <codec/seadHashCRC32.h>
#include <detail/aglFileIOMgr.h>
#include <detail/aglGPUMemBlockMgr.h>
#include <environment/aglCubeMapMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <nn/g3d/g3d_ResFile.h>
#include <postfx/aglBloom.h>
#include <postfx/aglDepthOfField.h>
#include <prim/seadMemUtil.h>
#include <resource/seadArchiveRes.h>
#include <utility/aglResParameter.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneGI.h"

namespace {

/// A parameter name of the environment parameter archive, with its length and hash.
struct EnvParamName {
    EnvParamName(const char* name, s32 length)
        : mName(name), mLength(length), mHash(sead::HashCRC32::calcHash(name, length)) {}

    const char* mName;  // 0x00
    s32 mLength;        // 0x08
    u32 mHash;          // 0x0c
};
KSYS_CHECK_SIZE_NX150(EnvParamName, 0x10);

/// The names of the parameters of the environment parameter archive, together with their lengths
/// and hashes.
struct EnvParamNames {
    EnvParamNames()
        : mAlignedSize(agl::detail::GPUMemBlockMgr::calcGPUMemoryAlignment(0x80)),
          mConvertPartsArray("convert_parts_array", 19),
          mNormalPartsArray("normal_parts_array", 18), mSetArray("set_array", 9),
          mParam("param", 5), mParts("parts", 5), mRefer("refer", 5), mName("name", 4),
          mTool("tool", 4), mArg("arg", 3), mAlign("align", 5), mExt("ext", 3), mFile("file", 4),
          mSignature("signature", 9) {}

    /// The GPU memory-aligned size of the parts buffer.
    u32 mAlignedSize;                 // 0x00
    EnvParamName mConvertPartsArray;  // 0x08
    EnvParamName mNormalPartsArray;   // 0x18
    EnvParamName mSetArray;           // 0x28
    EnvParamName mParam;              // 0x38
    EnvParamName mParts;              // 0x48
    EnvParamName mRefer;              // 0x58
    EnvParamName mName;               // 0x68
    EnvParamName mTool;               // 0x78
    EnvParamName mArg;                // 0x88
    EnvParamName mAlign;              // 0x98
    EnvParamName mExt;                // 0xa8
    EnvParamName mFile;               // 0xb8
    EnvParamName mSignature;          // 0xc8
};
KSYS_CHECK_SIZE_NX150(EnvParamNames, 0xd8);

const EnvParamNames sEnvParamNames;

}  // namespace

namespace gsys {

// NON_MATCHING: register allocation, stack slot layout, instruction scheduling and basic block
// layout differ, so the function does not match instruction-for-instruction.
void ModelSceneEnv::buildPartsSet(DataSet* data_set, sead::ArchiveRes* archive, sead::Heap* heap) {
    sead::ArchiveFileDevice device(archive);
    sead::DirectoryHandle handle;
    device.tryOpenDirectory(&handle, "");

    const u32 bgenv_hash = sead::HashCRC32::calcStringHash("bgenv");

    // Release the parts that were previously built for this data set.
    for (s32 type = 0; type < cPartsSetTypeNum; ++type) {
        Parts* parts = mAppliedParts[type];
        if (parts != nullptr && parts->mDataSet == data_set) {
            PartsSet* set = data_set->mPartsSetsByType[type];
            if (set != nullptr) {
                set->releaseBinary();
                set->mBinary->mData = nullptr;
                set->mBinary->mSize = 0;
                mAppliedParts[type] = nullptr;
            }
        }
    }

    while (true) {
        u32 entries_read = 0;
        sead::DirectoryEntry entry;
        const bool read_ok = device.tryReadDirectory(&entries_read, &handle, &entry, 1);
        if (entries_read == 0 || !read_ok)
            break;
        if (entry.is_directory)
            continue;

        const sead::SafeString extension = entry.name.getPart(entry.name.rfindIndex(".") + 1);
        const u32 extension_hash = sead::HashCRC32::calcStringHash(extension.cstr());
        if (extension_hash == bgenv_hash && extension == "bgenv")
            continue;

        const sead::SafeString filename = entry.name.getPart(entry.name.rfindIndex("/") + 1);

        sead::ArchiveRes::FileInfo file_info{};
        const void* file_data = archive->getFile(entry.name, &file_info);

        Parts* parts_by_type[cPartsTypeNum][cMaxPartsPerType] = {};
        for (s32 i = 0; i < data_set->mPartsSets.size(); ++i) {
            PartsSet* set = data_set->mPartsSets.unsafeAt(i);
            const bool matches = set->getPartsType() == 0 ?
                                     set->checkFile(filename, extension, extension_hash) :
                                     set->checkPartsFile(filename, extension, extension_hash);
            if (!matches)
                continue;

            const s32 parts_type = set->getPartsType();
            if (set->getBufferSize() < 0)
                agl::detail::GPUMemBlockMgr::calcGPUMemoryAlignment(-set->getBufferSize());

            set->mScene = mModelScene;
            if (set->mBinary->mData != file_data || set->mBinary->mSize != file_info.mLength) {
                set->mBinary->mData = file_data;
                set->mBinary->mSize = file_info.mLength;
            }
            set->prepareBinary();

            const s32 parts_num = set->getPartsNum();
            Parts** cache = parts_by_type[parts_type];
            bool created = false;
            if (cache[0] == nullptr) {
                if (parts_num != 0) {
                    u8 flags = Parts::Flag_Loaded;
                    if (set->getPartsType() == 0)
                        flags |= Parts::Flag_First;
                    for (s32 j = 0; j < parts_num; ++j) {
                        Parts* parts = allocateParts(data_set);
                        parts->mName = entry.name;
                        parts->mData = file_data;
                        parts->mDataSize = file_info.mLength;
                        parts->mIndex = j;
                        parts->mFlags |= flags;
                        set->makePartName(&parts->mSecondName, j);
                        flags = Parts::Flag_Loaded;
                        cache[j] = parts;
                    }
                }
                created = true;
            }

            for (s32 j = 0; j < parts_num; ++j) {
                PartsNode* node = mFreePartsNodes;
                if (node != nullptr)
                    mFreePartsNodes = static_cast<PartsNode*>(node->prev());
                node->init_();
                node->mParts = cache[j];
                ++mPartsNodeCount;
                set->mParts.pushBack(node);
            }

            if (!created)
                continue;

            if (parts_type == 3) {
                nn::g3d::ResFile* res_file =
                    nn::g3d::ResFile::ResCast(const_cast<void*>(file_data));
                if (data_set->mModelResource == nullptr) {
                    ModelResource::CreateArg arg(res_file);
                    data_set->mModelResource = ModelResource::create_(arg, heap).mResource;
                }
            } else if (parts_type == 2) {
                nn::g3d::ResFile* res_file =
                    nn::g3d::ResFile::ResCast(const_cast<void*>(file_data));
                if (data_set->mModelResource == nullptr) {
                    ModelResource::CreateArg arg(res_file);
                    data_set->mModelResource = ModelResource::create_(arg, heap).mResource;
                }
                for (s32 j = 0; j < agl::g3d::ResFile::GetTextureCount(res_file); ++j) {
                    nn::gfx::ResTexture& res_texture = agl::g3d::ResFile::GetTexture(res_file, j);
                    agl::TextureData texture_data;
                    agl::g3d::TextureDataInitializerG3D::initialize(&texture_data, res_texture);
                    sead::SafeString texture_name(agl::g3d::ResFile::GetTextureName(res_file, j));
                    data_set->mTextureNames[j] = texture_name;
                    data_set->mTextureSamplers[j].applyTextureData(texture_data);
                }
                data_set->mTextureCount = agl::g3d::ResFile::GetTextureCount(res_file);
            }
        }
    }

    // Only the first entry of each row is the sentinel that tells whether the row is in use.
    Parts* default_parts[cPartsSetTypeNum][cMaxDefaultPartsPerType];
    for (s32 i = 0; i < cPartsSetTypeNum; ++i)
        default_parts[i][0] = nullptr;
    for (s32 i = 0; i < data_set->mPartsSets.size(); ++i) {
        PartsSet* set = data_set->mPartsSets.unsafeAt(i);
        const s32 parts_type = set->mType;
        for (s32 j = 0; j < i; ++j) {
            PartsSet* other = data_set->mPartsSets.unsafeAt(j);
            if (sead::SafeString(set->getExtension()) == sead::SafeString(other->getExtension())) {
                memcpy(default_parts[parts_type], default_parts[other->mType],
                       sizeof(default_parts[parts_type]));
                break;
            }
        }
        Parts** cache = default_parts[parts_type];
        if (set->getDefaultPartsNum() != 0 && cache[0] == nullptr) {
            const s32 default_parts_num = set->getDefaultPartsNum();
            for (s32 j = 0; j < default_parts_num; ++j) {
                Parts* parts = allocateParts(data_set);
                parts->mName.format("***.%s", set->getExtension());
                parts->mFlags |= Parts::Flag_Loaded | Parts::Flag_Fallback;
                parts->mData = nullptr;
                parts->mDataSize = 0;
                parts->mIndex = -1 - j;
                set->makeDefaultPartName(&parts->mSecondName, j);
                cache[j] = parts;
            }
            cache[set->getDefaultPartsNum()] = nullptr;
        }
        for (Parts** p = cache; *p != nullptr; ++p) {
            PartsNode* node = mFreePartsNodes;
            if (node != nullptr)
                mFreePartsNodes = static_cast<PartsNode*>(node->prev());
            node->init_();
            node->mParts = *p;
            ++mPartsNodeCount;
            set->mParts.pushBack(node);
        }
    }

    device.tryCloseDirectory(&handle);
}

// NON_MATCHING: the compiler assigns the parts set index to a stack slot instead of a register and
// materialises the string vtable and null character addresses at every use, so the prologue and
// the instruction scheduling differ; the calls made and the values compared are identical.
bool ModelSceneEnv::getParts(PartsSet** out_set, Parts** out_parts, DataSet* data_set,
                             const sead::SafeString& name, const sead::SafeString& second_name,
                             const sead::SafeString& default_parts_name, u32 index) const {
    sead::SafeString extension;
    sead::FixedSafeString<260> filename(name);
    agl::detail::ReplaceDirectoryDelimiter(&filename, '/', true);

    *out_set = nullptr;
    *out_parts = nullptr;

    const s32 dot_index = filename.rfindIndex(".");
    if (dot_index < 0)
        return false;

    extension = filename.getPart(dot_index + 1);
    const u32 extension_hash = sead::HashCRC32::calcStringHash(extension.cstr());

    for (PartsSet& set : data_set->mPartsSets) {
        if (static_cast<u32>(set.mType) < index)
            continue;
        if (!set.checkPartsFile(filename, extension, extension_hash))
            continue;
        if (sead::SafeString(set.getDefaultPartsName()) != default_parts_name)
            continue;

        for (PartsNode& node : set.mParts) {
            if ((node.mParts->mFlags & Parts::Flag_Loaded) == 0)
                continue;
            if (!(node.mParts->mName == filename))
                continue;
            if (!node.mParts->mSecondName.isEmpty() && node.mParts->mSecondName != second_name)
                continue;
            *out_set = &set;
            *out_parts = node.mParts;
            return true;
        }
    }

    return false;
}

bool ModelSceneEnv::checkMissingParts(const DataSet* data_set, const sead::SafeString& name,
                                      const sead::SafeString& second_name) const {
    for (PartsNode& node : data_set->mEnvSetParts) {
        if (node.mParts->mName == name &&
            (node.mParts->mSecondName.isEmpty() || node.mParts->mSecondName == second_name))
            return true;
    }

    return false;
}

// NON_MATCHING: our build folds the \"has lists\"/\"has objects\" tests of the parameter list and
// parameter object begin() helpers into the preceding emptiness tests, so the iterators are not
// re-selected as null, and the compiler adds register copies for the iterator of the parts array
// scan and schedules the loops differently; the parameters read and the parts built are identical.
void ModelSceneEnv::buildConvertPartsSet(DataSet* data_set,
                                         const agl::utl::ResParameterArchive& archive) {
    const agl::utl::ResParameterList root = archive.getRootList();

    auto list_it = root.listBegin();
    for (; list_it != root.listEnd(); ++list_it) {
        if (list_it.getList().getParameterListNameHash() == sEnvParamNames.mConvertPartsArray.mHash)
            break;
    }

    const agl::utl::ResParameterList parts_array = list_it.getList();
    if (!parts_array || parts_array.getResParameterListNum() == 0)
        return;

    for (auto it = parts_array.listBegin(); it != parts_array.listEnd(); ++it) {
        const agl::utl::ResParameterList params = it.getList().getResParameterList(0);
        for (auto obj_it = params.objBegin(); obj_it != params.objEnd(); ++obj_it) {
            const sead::SafeString name = obj_it.getObj().getResParameter(0).getData<const char>();
            if (name.isEmpty())
                continue;

            // The parts are matched with the extension of their name, or with their name when
            // there is no extension. A name whose part after the last '.' starts with a directory
            // delimiter has no extension either.
            const s32 dot_index = name.rfindIndex(".");
            const bool has_extension =
                dot_index >= 0 && !name.getPart(dot_index + 1).startsWith("/");
            const sead::SafeString extension = has_extension ?
                                                   name.getPart(dot_index + 1) :
                                                   name.getPart(name.rfindIndex("/") + 1);
            const u32 extension_hash = sead::HashCRC32::calcStringHash(extension.cstr());
            const u8 flags = has_extension ?
                                 static_cast<u8>(Parts::Flag_First | Parts::Flag_Convert) :
                                 Parts::Flag_First;

            Parts* parts = nullptr;
            for (PartsSet& set : data_set->mPartsSets) {
                if (set.getPartsType() == 0 || (set.getPartsType() == 4) == has_extension)
                    continue;
                if (!set.checkFile(name, extension, extension_hash))
                    continue;
                if (parts == nullptr) {
                    parts = allocateParts(data_set);
                    parts->mName = name;
                    parts->mFlags |= flags;
                }

                PartsNode* node = mFreePartsNodes;
                if (node != nullptr)
                    mFreePartsNodes = static_cast<PartsNode*>(node->prev());
                node->init_();
                node->mParts = parts;
                ++mPartsNodeCount;
                set.mParts.pushBack(node);
            }
        }
    }
}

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
        return static_cast<s32>(index) < mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSetNum();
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
        return static_cast<s32>(state) < mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSetNum();
    default:
        return false;
    }
}

s32 ModelSceneEnv::AreaEnvGetter::getIndividualNum(u32 type) const {
    switch (type) {
    case 0:
        return mEnv->mModelScene->mEnvObjMgr.getObjectNum(agl::pfx::BloomObj::sTypeInfo->id);
    case 1:
        return mEnv->mModelScene->mEnvObjMgr.getObjectNum(agl::pfx::DepthOfFieldObj::sTypeInfo->id);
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
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSetNum();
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
        const agl::env::EnvObjSetMgr& mgr = mEnv->mModelScene->mEnvObjSetMgr;
        const agl::env::EnvObjSet* set = nullptr;
        if (mgr.getEnvObjSetNum() > index)
            set = mgr.getEnvObjSet(index);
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
        return mEnv->mModelScene->mEnvObjSetMgr.getEnvObjSetNum();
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
        const agl::env::EnvObjSetMgr& mgr = mEnv->mModelScene->mEnvObjSetMgr;
        const agl::env::EnvObjSet* set = nullptr;
        if (mgr.getEnvObjSetNum() > sub_index)
            set = mgr.getEnvObjSet(sub_index);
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
