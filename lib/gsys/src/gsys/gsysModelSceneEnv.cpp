#include <gsys/gsysModelSceneEnv.h>

#include <basis/seadNew.h>
#include <codec/seadHashCRC32.h>
#include <detail/aglFileIOMgr.h>
#include <detail/aglGPUMemBlockMgr.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <environment/aglCubeMapMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <heap/seadHeap.h>
#include <nn/g3d/g3d_ResFile.h>
#include <nn/g3d/g3d_ResModel.h>
#include <nn/os.h>
#include <postfx/aglBloom.h>
#include <postfx/aglDepthOfField.h>
#include <prim/seadMemUtil.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSharcArchiveRes.h>
#include <time/seadTickSpan.h>
#include <utility/aglResParameter.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneGI.h"

// TODO: these belong in <detail/aglFileIOMgr.h>, which does not declare them yet.
namespace agl::detail {
u64 GetFileTime(const sead::SafeStringBase<char>& path);
void CreateAbsolutePath(sead::BufferedSafeStringBase<char>* out,
                        const sead::SafeStringBase<char>& base,
                        const sead::SafeStringBase<char>& path);
}  // namespace agl::detail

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

/// The parameter names of the environment parameter archive.
struct EnvParamNames {
    EnvParamNames()
        : mConvertPartsArray("convert_parts_array", 19),
          mNormalPartsArray("normal_parts_array", 18), mSetArray("set_array", 9),
          mParam("param", 5), mParts("parts", 5), mRefer("refer", 5), mName("name", 4),
          mTool("tool", 4), mArg("arg", 3), mAlign("align", 5), mExt("ext", 3), mFile("file", 4),
          mSignature("signature", 9) {}

    u8 _00[0x08];                     // 0x00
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

/// The default texture samplers the scene falls back to; entries 10 and 11 hold the environment
/// map samplers.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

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
            if (node.mParts->mName != filename)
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

// NON_MATCHING: the compiler folds the parts array null test and the parameter object begin()
// null selection into the preceding emptiness tests, which already show those pointers non-null,
// adds register copies for the iterator of the parts array scan and schedules the loops
// differently; the parameters read and the parts built are identical.
void ModelSceneEnv::buildConvertPartsSet(DataSet* data_set,
                                         const agl::utl::ResParameterArchive& archive) {
    const agl::utl::ResParameterList root = archive.getRootList();

    agl::utl::ResParameterList parts_array{};
    for (auto it = root.listBegin(); it != root.listEnd(); ++it) {
        if (it.getList().getParameterListNameHash() != sEnvParamNames.mConvertPartsArray.mHash)
            continue;
        parts_array = it.getList();
        break;
    }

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

        if (light_map->getName() == name)
            return 0;

        for (s32 i = 0; i < light_map->mSubLightMaps.size(); ++i) {
            if (light_map->mSubLightMaps[i]->getName() == name)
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
        name = &light_map->mName.ref();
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
        name = &light_map->mName.ref();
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

s32 ModelSceneEnv::searchEnvSetIndex(const sead::SafeString& name, u32 data_set_index) const {
    const DataSet* data_set = getDataSet(data_set_index);

    const EnvSet* env_sets = data_set->mEnvSetBuffer.getBufferPtr();
    const s32 num = data_set->mEnvSetBuffer.size();
    for (s32 i = 0; i != num; ++i) {
        if (!env_sets[i].mIsValid)
            continue;
        if (env_sets[i].mName == name)
            return i;
    }

    return -1;
}

// NON_MATCHING: the compiler keeps the light map manager pointer in a different register and
// schedules the parts set loop differently, so the function is not instruction-for-instruction
// identical; the calls made, the parts released and the values stored are the same.
void ModelSceneEnv::applyEnvSetFromIndex(u32 env_set_index, bool apply, u32 data_set_index) {
    DataSet* data_set = getDataSet(data_set_index);
    EnvSet& env_set = getEnvSet(data_set, env_set_index);

    if (apply) {
        for (s32 i = 0; i < cPartsSetTypeNum; ++i) {
            Parts* parts = mAppliedParts[i];
            if (parts == nullptr || parts->mDataSet != data_set)
                continue;

            PartsSet* set = data_set->mPartsSetsByType[i];
            if (set != nullptr) {
                set->releaseBinary();
                set->mBinary->mData = nullptr;
                set->mBinary->mSize = 0;
                mAppliedParts[i] = nullptr;
            }
        }

        mModelScene->mEnvObjMgr.clear(-1);
    }

    for (s32 i = 0; i < cPartsSetTypeNum; ++i) {
        PartsSet* set = data_set->mPartsSetsByType[i];
        if (set == nullptr)
            continue;

        Parts* parts = env_set.mParts[i];
        set->mScene = mModelScene;
        set->preprocess();
        if (parts != nullptr) {
            const void* data = parts->mData;
            const u32 data_size = parts->mDataSize;
            set->mScene = mModelScene;
            if (set->mBinary->mData != data || set->mBinary->mSize != data_size) {
                set->mBinary->mData = data;
                set->mBinary->mSize = data_size;
            }
            set->prepareBinary();
            set->setup(parts, data_set->mDirectory);
            mAppliedParts[i] = parts;
        }
        set->postprocess();
    }

    Parts* area_env_parts = env_set.mParts[cPartsSetType_AreaEnv];
    if (area_env_parts != nullptr && mModelScene->mSnapshotTextureMgr != nullptr) {
        const agl::utl::ResParameterArchive archive(area_env_parts->mData);
        mModelScene->mSnapshotTextureMgr->mLightMapMgr.applyResParameterArchive(archive);
    }

    data_set->mAppliedEnvSetIndex = static_cast<s32>(env_set_index);
    if (apply)
        mModelScene->bindEnv_();

    if (mModelScene->mGI.getCubeMapMgr() != nullptr)
        mModelScene->mGI.getCubeMapMgr();

    ++mApplyCount;
    if (mApplyCallback != nullptr) {
        ApplyCallbackArg arg;
        arg.mModelScene = mModelScene;
        arg.mEnvSetIndex = env_set_index;
        arg.mDataSetIndex = data_set_index;
        mApplyCallback->invoke(arg);
    }
}

// NON_MATCHING: the cube map array support byte is sixteen bits wide in the original but eight
// bits wide in agl::env::CubeMapMgr, and the constant part of the default sampler index is folded
// into the register instead of the load displacement; the samplers selected and the values stored
// are identical.
void ModelSceneEnv::setEnvMap(const nn::gfx::ResTexture* texture, u32 index) {
    const agl::TextureSampler* sampler;
    bool valid;
    if (texture != nullptr) {
        agl::g3d::TextureDataInitializerG3D::initialize(&mEnvMap.mTextureData,
                                                        const_cast<nn::gfx::ResTexture&>(*texture));
        if (mModelScene->mGI.getCubeMapMgr() != nullptr)
            mModelScene->mGI.getCubeMapMgr();

        mEnvMap.mSampler.applyTextureData(mEnvMap.mTextureData);
        mEnvMap.mSampler.mSamplerObject.mLodClampMax = static_cast<f32>(mEnvMapLodClampMax);
        mEnvMap.mSampler.setDirtyFlag(8);
        mEnvMap.mIndex = index;
        sampler = &mEnvMap.mSampler;
        valid = true;
    } else {
        const u32 default_index =
            mModelScene->mGI.getCubeMapMgr() != nullptr ?
                (mModelScene->mGI.getCubeMapMgr()->mCubeMapArraySupported & 1) + 5 :
                5;
        sampler = sDefaultPassTextureSamplers[default_index + 5];
        valid = false;
    }
    mEnvMapSampler = sampler;
    mEnvMap.mIsValid = valid;
}

// NON_MATCHING: the cube map array support byte is sixteen bits wide in the original but eight
// bits wide in agl::env::CubeMapMgr, and the constant part of the default sampler index is folded
// into the register instead of the load displacement; the samplers selected and the values stored
// are identical.
void ModelSceneEnv::setSnapshotEnvMap(const nn::gfx::ResTexture* texture, u32 index) {
    const agl::TextureSampler* sampler;
    bool valid;
    if (texture != nullptr) {
        agl::g3d::TextureDataInitializerG3D::initialize(&mSnapshotEnvMap.mTextureData,
                                                        const_cast<nn::gfx::ResTexture&>(*texture));
        if (mModelScene->mGI.getCubeMapMgr() != nullptr)
            mModelScene->mGI.getCubeMapMgr();

        mSnapshotEnvMap.mSampler.applyTextureData(mSnapshotEnvMap.mTextureData);
        mSnapshotEnvMap.mSampler.mSamplerObject.mLodClampMax = static_cast<f32>(mEnvMapLodClampMax);
        mSnapshotEnvMap.mSampler.setDirtyFlag(8);
        mSnapshotEnvMap.mIndex = index;
        sampler = &mSnapshotEnvMap.mSampler;
        valid = true;
    } else {
        const u32 default_index =
            mModelScene->mGI.getCubeMapMgr() != nullptr ?
                (mModelScene->mGI.getCubeMapMgr()->mCubeMapArraySupported & 1) + 5 :
                5;
        sampler = sDefaultPassTextureSamplers[default_index + 5];
        valid = false;
    }
    mSnapshotTextureSampler = sampler;
    mSnapshotEnvMap.mIsValid = valid;
}

// NON_MATCHING: the parameter list scans, the string temporaries and the parts lookups are
// scheduled differently (the stack slots and the loop unrolling do not match), so the function is
// not instruction-for-instruction identical; the parameters read, the parts created and the
// environment sets built are the same.
void ModelSceneEnv::buildEnvSet(DataSet* data_set, const agl::utl::ResParameterArchive& archive) {
    const agl::utl::ResParameterList root = archive.getRootList();

    agl::utl::ResParameterList set_array{};
    for (auto it = root.listBegin(); it != root.listEnd(); ++it) {
        if (it.getList().getParameterListNameHash() != sEnvParamNames.mSetArray.mHash)
            continue;
        set_array = it.getList();
        break;
    }
    if (!set_array)
        return;

    s32 env_set_index = 0;
    for (auto set_it = set_array.listBegin(); set_it != set_array.listEnd(); ++set_it) {
        const agl::utl::ResParameterList env_set_params = set_it.getList();

        // The name of the environment set is the first parameter of its first object.
        const sead::SafeString env_name =
            env_set_params.getResParameterObj(0).getResParameter(0).getData<const char>();
        if (env_name.isEmpty())
            continue;

        EnvSet& env_set = getEnvSet(data_set, static_cast<u32>(env_set_index));
        env_set.mPartsSetIndex = -1;
        env_set.mName.clear();
        memset(env_set.mParts, 0, sizeof(env_set.mParts));
        env_set.mIsValid = true;
        env_set.mName = env_name;
        ++data_set->mBuiltEnvSetCount;
        ++env_set_index;

        const agl::utl::ResParameterList refs = env_set_params.getResParameterList(0);
        for (auto obj_it = refs.objBegin(); obj_it != refs.objEnd(); ++obj_it) {
            sead::SafeString file;
            sead::SafeString name;
            sead::SafeString signature;
            for (auto p_it = obj_it.getObj().begin(); p_it != obj_it.getObj().end(); ++p_it) {
                const agl::utl::ResParameter param = *p_it;
                const char* data = param.getData<const char>();
                const u32 hash = param.getParameterNameHash();
                if (hash == sEnvParamNames.mFile.mHash)
                    file = data;
                else if (hash == sEnvParamNames.mName.mHash)
                    name = data;
                else if (hash == sEnvParamNames.mSignature.mHash)
                    signature = data;
            }

            if (file.isEmpty())
                continue;

            // Apply the parts the reference names to the environment set, one parts set type per
            // entry. A type that is already taken is skipped by asking for the next parts set.
            Parts* parts = nullptr;
            PartsSet* parts_set = nullptr;
            bool found = getParts(&parts_set, &parts, data_set, file, name, signature, 0);
            while (found) {
                if (env_set.mParts[parts_set->mType] == nullptr) {
                    env_set.mParts[parts_set->mType] = parts;
                    break;
                }
                found = getParts(&parts_set, &parts, data_set, file, name, signature,
                                 parts_set->mType + 1);
            }
            if (found)
                continue;

            // No parts set holds the reference, so create a fallback part for it unless it
            // already exists.
            const sead::SafeString second_name =
                file != name ? name : sead::SafeString::cEmptyString;
            if (checkMissingParts(data_set, file, second_name))
                continue;

            Parts* fallback = allocateParts(data_set);
            fallback->mName = file;
            fallback->mSecondName = second_name;
            fallback->mFlags |= Parts::Flag_EnvSetReference;

            PartsNode* node = mFreePartsNodes;
            if (node != nullptr)
                mFreePartsNodes = static_cast<PartsNode*>(node->prev());
            node->init_();
            node->mParts = fallback;
            ++mPartsNodeCount;
            data_set->mEnvSetParts.pushFront(node);
        }
    }
}

// NON_MATCHING: the compiler keeps the parts set pointer and the loop counter in different
// registers and unrolls the parts array scan differently, so the function is not
// instruction-for-instruction identical; the parts that are cleared and marked are the same.
void ModelSceneEnv::updateReferenceInfo() {
    const u32 num_data_sets = static_cast<u32>(mNumDataSets);
    for (u64 d = 0; d != num_data_sets; ++d) {
        DataSet* data_set = &mDataSets[d];

        for (PartsSet& set : data_set->mPartsSets) {
            for (PartsNode& node : set.mParts) {
                Parts* parts = node.mParts;
                if (parts->mFlags & Parts::Flag_Loaded)
                    parts->mIsReferenced = false;
            }
        }

        const u32 num_env_sets = static_cast<u32>(data_set->mEnvSets.size());
        const EnvSet* const* env_sets = data_set->mEnvSets.getBufferPtr();
        for (u32 i = 0; i != num_env_sets; ++i) {
            const EnvSet* env_set = env_sets[i];
            for (s32 t = 0; t < cPartsSetTypeNum; ++t) {
                Parts* parts = env_set->mParts[t];
                if (parts != nullptr)
                    parts->mIsReferenced = true;
            }
        }
    }
}

// NON_MATCHING: the sead resource factory objects and the create argument are materialised in a
// different order and the stack slots and the call scheduling differ, so the function is not
// instruction-for-instruction identical; the archive created, the parts built and the resources
// released are the same.
void ModelSceneEnv::loadBinaryImpl(DataSet* data_set, const void* data, u64 size,
                                   sead::Heap* heap) {
    sead::ResourceMgr::CreateArg arg;
    sead::DirectResourceFactory<sead::SharcArchiveRes> factory;

    arg.buffer = const_cast<u8*>(static_cast<const u8*>(data));
    arg.file_size = static_cast<u32>(size);
    arg.buffer_size = static_cast<u32>(size);
    arg.heap = heap;
    arg.alignment = 4;

    sead::ArchiveRes* env_archive = static_cast<sead::ArchiveRes*>(factory.create(arg));

    data_set->mAppliedEnvSetIndex = -1;
    buildPartsSet(data_set, env_archive, heap);

    const void* env_binary = nullptr;
    u32 env_binary_size = 0;
    if (searchEnvBinary(&env_binary, &env_binary_size, env_archive)) {
        const agl::utl::ResParameterArchive parameter_archive(env_binary);
        buildConvertPartsSet(data_set, parameter_archive);
        buildEnvSet(data_set, parameter_archive);
    }

    if (sead::ResourceMgr* mgr = sead::ResourceMgr::instance())
        mgr->unload(env_archive);

    for (s32 i = 0; i < cPartsSetTypeNum; ++i) {
        Parts* parts = mAppliedParts[i];
        if (parts == nullptr || parts->mDataSet != data_set)
            continue;

        PartsSet* set = data_set->mPartsSetsByType[i];
        if (set != nullptr) {
            set->releaseBinary();
            set->mBinary->mData = nullptr;
            set->mBinary->mSize = 0;
            mAppliedParts[i] = nullptr;
        }
    }

    updateReferenceInfo();
}

void ModelSceneEnv::freeResource(DataSet* data_set, bool free) {
    if (free) {
        if (data_set->mModelResource != nullptr)
            ModelResource::destroy(data_set->mModelResource);

        if (data_set->mFileData != nullptr) {
            for (ResourceInfo& info : mResources.robustRange()) {
                if (info.mDataSet == data_set) {
                    mResources.erase(&info);
                    delete &info;
                }
            }
        }

        if (data_set->mFileData != nullptr)
            operator delete(data_set->mFileData);
    }

    data_set->mModelResource = nullptr;
    data_set->mFileData = nullptr;
    data_set->mFileSize = 0;
}

ModelSceneEnv::ResourceInfo::ResourceInfo(sead::Heap* heap, const sead::SafeString& path)
    : mPath(heap, path, 8), mFileTime(0), mIsFileTimeValid(true), mDataSet(nullptr) {
    mFileTime = agl::detail::GetFileTime(mPath);
    if (mFileTime == 0)
        mIsFileTimeValid = false;
}

// NON_MATCHING: our build clears the area environment names with a one-byte write instead of
// zeroing their buffers, and schedules the data set, model and parts scans differently, so the
// function is not instruction-for-instruction identical; the model that is looked up and the
// names that are set are the same.
void ModelSceneEnv::setAreaEnv(const nn::g3d::ResModel* model) {
    mModelScene->mAreaEnv.setResource(model);
    if (model == nullptr)
        return;

    mModelScene->mAreaEnv.mAreaEnvKeyName.clear();
    mModelScene->mAreaEnv.mAreaEnvName.clear();

    const u32 num_data_sets = static_cast<u32>(mNumDataSets);
    for (u32 i = 0; i != num_data_sets; ++i) {
        DataSet* data_set = getDataSet(i);
        PartsSet* set = data_set->mPartsSetsByType[cPartsSetType_Model];
        if (set == nullptr)
            continue;

        // Count the models of the parts that do not hold the given model.
        s32 count = 0;
        bool found = false;
        for (PartsNode& node : set->mParts) {
            Parts* parts = node.mParts;
            if ((parts->mFlags & Parts::Flag_Loaded) == 0)
                continue;

            nn::g3d::ResFile* res_file = nn::g3d::ResFile::ResCast(const_cast<void*>(parts->mData));
            const u16 num_models = res_file->mModelCount;
            if (num_models == 0)
                continue;

            s32 m = 0;
            for (; m < num_models; ++m) {
                if (&res_file->mModels[m] == model) {
                    found = true;
                    break;
                }
            }
            if (found)
                break;

            count += num_models;
        }
        if (found)
            continue;

        // The given model is not in this data set, so name the area environment after the
        // first part that corresponds to the collected model count.
        for (PartsNode& node : set->mParts) {
            Parts* parts = node.mParts;
            if ((parts->mFlags & Parts::Flag_First) == 0)
                continue;

            --count;
            if (count == 0) {
                mModelScene->mAreaEnv.mAreaEnvKeyName = data_set->mDirectory;
                mModelScene->mAreaEnv.mAreaEnvName = parts->mName;
                break;
            }
        }
    }
}

// NON_MATCHING: the compiler keeps the parts set and the loop counters in different registers and
// does not unroll the parts set index rebuild, so the function is not instruction-for-instruction
// identical; the parts set that is removed, updated and re-indexed is the same.
void ModelSceneEnv::pushUserBinarySlot(s32 slot, const sead::SafeString& extension, u32 alignment,
                                       bool enabled, const sead::SafeString& name,
                                       u32 data_set_index) {
    DataSet* data_set = getDataSet(data_set_index);
    PartsSetUserBin* parts_set = data_set->mUserBinaryPartsSets[slot];

    const s32 num_parts_sets = data_set->mPartsSets.size();
    for (s32 i = 0; i < num_parts_sets; ++i) {
        if (data_set->mPartsSets.unsafeAt(i) == parts_set) {
            data_set->mPartsSets.erase(i, 1);
            break;
        }
    }

    parts_set->mName.copy(name);
    parts_set->setExtension(extension);
    parts_set->mAlignment = alignment;
    parts_set->mIsEnabled = enabled;

    if (data_set->mPartsSets.size() < data_set->mPartsSets.capacity())
        data_set->mPartsSets.pushBack(parts_set);

    // The parts sets are indexed by their type again.
    memset(data_set->mPartsSetsByType, 0, sizeof(data_set->mPartsSetsByType));
    for (s32 i = 0; i < data_set->mPartsSets.size(); ++i) {
        PartsSet* set = data_set->mPartsSets.unsafeAt(i);
        data_set->mPartsSetsByType[set->mType] = set;
    }
}

// NON_MATCHING: the compiler loads the buffer pointers in a different order and materialises the
// empty result on a different path, so the function is not instruction-for-instruction identical;
// the binary data, size and name returned are the same.
ModelSceneEnv::UserBinarySlot ModelSceneEnv::getApplyUserBinarySlot(u32 slot,
                                                                    u32 data_set_index) const {
    DataSet* data_set = getDataSet(data_set_index);

    UserBinarySlot slot_info{};
    const s32 env_set_index = data_set->mAppliedEnvSetIndex;
    if (env_set_index < 0)
        return slot_info;

    if (static_cast<u32>(env_set_index) < static_cast<u32>(data_set->mBuiltEnvSetCount)) {
        EnvSet& env_set = getEnvSet(data_set, static_cast<u32>(env_set_index));
        PartsSet* parts_set = data_set->mUserBinaryPartsSets.unsafeAt(slot);

        Parts* parts = env_set.mParts[parts_set->mType];
        if (parts != nullptr) {
            slot_info.mData = parts->mData;
            slot_info.mSize = parts->mDataSize;
            slot_info.mName = parts->mName.cstr();
        }
    }

    return slot_info;
}

void ModelSceneEnv::setFilenameImpl(DataSet* data_set, const sead::SafeString& filename) {
    data_set->mFilename.copy(filename);
    agl::detail::ReplaceDirectoryDelimiter(&data_set->mFilename, '/', false);

    const s32 index = data_set->mFilename.rfindIndex("/");
    if (index < 0)
        return;

    data_set->mFilename.getBuffer()[index] = '\0';
    data_set->mDirectory = data_set->mFilename;
    data_set->mFileName = sead::SafeString(data_set->mFilename.getBuffer() + index + 1);
}

// NON_MATCHING: the compiler lays the command string temporaries and the absolute path out on the
// stack differently and schedules the resource creation and the parts set scan differently, so the
// function is not instruction-for-instruction identical; the command built, the file loaded, the
// resources created and the parts sets scanned are the same.
bool ModelSceneEnv::load_(DataSet* data_set, const sead::SafeString& filename,
                          const sead::SafeString& arg, bool set_filename) {
    clearImpl(data_set, mFreeResource);

    // The environment file is generated from its parts by a host-side batch script. Its command
    // line is built here; the file the batch writes is what is actually loaded.
    sead::SafeString batch_path("%AGL_ROOT%\\..\\gsys\\tools\\bat\\archiveEnvFile.bat");
    sead::SafeString temp_path("%AGL_ROOT%\\..\\gsys\\tools\\temporary\\tempModelSceneEnv.genvb");
    sead::SafeString window_mode("WaitEnd = True, NoWindow = True, WindowStyle = Hidden");
    sead::SafeString nx("--nx");

    const s32 command_size = sead::SafeString("File  = , Arg =  , ").calcLength() +
                             batch_path.calcLength() + filename.calcLength() +
                             temp_path.calcLength() + arg.calcLength() + window_mode.calcLength() +
                             1;
    char* command_buffer = static_cast<char*>(mHeap->alloc(command_size, 4));
    sead::BufferedSafeString command(command_buffer, command_size);
    command.format("File = %s, Arg = %s %s %s %s, %s", batch_path.cstr(), filename.cstr(),
                   temp_path.cstr(), arg.cstr(), nx.cstr(), window_mode.cstr());
    mHeap->free(command_buffer);

    if (!agl::detail::LoadFile(&data_set->mFileData, &data_set->mFileSize, mHeap, mFileAlignment,
                               temp_path, -1))
        return false;

    if (set_filename)
        setFilenameImpl(data_set, filename);

    loadBinaryImpl(data_set, data_set->mFileData, data_set->mFileSize, mHeap);

    // Watch the files of the parts that were converted from the environment parameter archive.
    for (PartsNode& node : data_set->mConvertParts) {
        Parts* parts = node.mParts;
        if ((parts->mFlags & (Parts::Flag_Convert | Parts::Flag_EnvSetReference)) !=
            Parts::Flag_Convert)
            continue;

        sead::FixedSafeString<260> absolute_path;
        agl::detail::CreateAbsolutePath(&absolute_path, data_set->mDirectory, parts->mName);

        ResourceInfo* info = new (mHeap, 8) ResourceInfo(mHeap, absolute_path);
        info->mDataSet = data_set;
        mResources.pushFront(info);
    }

    if (!data_set->mDirectory.isEmpty()) {
        const s32 num_parts_sets = data_set->mPartsSets.size();
        for (s32 i = 0; i < num_parts_sets; ++i)
            data_set->mPartsSets.unsafeAt(i)->getModelName();
    }

    return true;
}

void ModelSceneEnv::calc() {
    if (!mIsCheckUpdateEnabled)
        return;

    const s64 now = nn::os::GetSystemTick().GetInt64Value();
    const s64 elapsed = sead::TickSpan(now - static_cast<s64>(mLastCheckTick)).toMilliSeconds();
    if (elapsed <= static_cast<s64>(mCheckIntervalMs))
        return;

    mLastCheckTick = static_cast<u64>(nn::os::GetSystemTick().GetInt64Value());

    DataSet* data_set = checkUpdate();
    if (data_set == nullptr)
        return;

    agl::driver::GraphicsDriverMgr::instance()->waitDrawDone();

    u32 data_set_index = static_cast<u32>(-1);
    for (s32 i = 0; i < mNumDataSets; ++i) {
        if (data_set == getDataSet(static_cast<u32>(i))) {
            data_set_index = static_cast<u32>(i);
            break;
        }
    }

    DataSet* ds = getDataSet(data_set_index);
    const s32 env_set_index = ds->mAppliedEnvSetIndex;

    sead::FormatFixedSafeString<260> path("%s/%s", ds->mDirectory.cstr(), ds->mFileName.cstr());
    load_(ds, path, path, true);

    if (env_set_index >= 0)
        applyEnvSetFromIndex(static_cast<u32>(env_set_index), true, data_set_index);
}

// NON_MATCHING: the compiler detects the end of the resource list with a node comparison while our
// build checks the object pointer, and schedules the file time load differently, so the function
// is not instruction-for-instruction identical; the resources checked, the cursor and the data set
// returned are the same.
ModelSceneEnv::DataSet* ModelSceneEnv::checkUpdate() const {
    const s32 num_resources = mResources.size();
    if (num_resources == 0)
        return nullptr;

    if (mCheckCursor >= num_resources)
        mCheckCursor = 0;

    ResourceInfo* info = mResources.nth(mCheckCursor);
    if (info == nullptr) {
        mCheckCursor += 1;
        return nullptr;
    }

    s32 checked = 0;
    while (checked < mCheckMaxCount) {
        DataSet* data_set = info->mDataSet;
        if (!data_set->mDirectory.isEmpty() && info->mIsFileTimeValid) {
            const u64 file_time = agl::detail::GetFileTime(info->mPath);
            if (info->mFileTime != file_time) {
                info->mFileTime = agl::detail::GetFileTime(info->mPath);
                mCheckCursor += checked + 1;
                return data_set;
            }
        }

        info = mResources.next(info);
        ++checked;
        if (info == nullptr)
            break;
    }

    mCheckCursor += checked + 1;
    return nullptr;
}

void ModelSceneEnv::drawDebug(agl::DrawContext*, const ModelSceneContext&) const {}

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
