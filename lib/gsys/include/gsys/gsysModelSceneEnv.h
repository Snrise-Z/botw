#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class ArchiveRes;
class Heap;
}  // namespace sead

namespace ksys::res {
class GParamListObject;
}

namespace nn::gfx {
class ResTexture;
}

namespace nn::g3d {
class ResModel;
}

namespace agl {
namespace utl {
struct ResParameterArchive;
}  // namespace utl
}  // namespace agl

namespace gsys {

class ModelResource;
class ModelScene;

/// The component that owns the scene's environment.
class ModelSceneEnv : public ModelSceneComponent {
public:
    static constexpr s32 cPartsSetTypeNum = 0x30;
    static constexpr s32 cPartsTypeNum = 5;
    static constexpr s32 cMaxPartsPerType = 0x40;
    static constexpr s32 cMaxDefaultPartsPerType = 0x10;
    /// The parts set type of the area environment.
    static constexpr s32 cPartsSetType_AreaEnv = 20;
    /// The parts set type of the scene's models.
    static constexpr s32 cPartsSetType_Model = 32;

    struct Parts;
    struct DataSet;

    /// One node of the list of parts a parts set owns.
    struct PartsNode : sead::ListNode {
        Parts* mParts;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(PartsNode, 0x18);

    /// The binary of a parts set, loaded from the environment archive.
    struct PartsBinary {
        const void* mData;  // 0x00
        u32 mSize;          // 0x08
    };
    KSYS_CHECK_SIZE_NX150(PartsBinary, 0x10);

    /// A set of environment parts. Parts sets that hold binary or string data are created as
    /// derived classes which override the processing steps below.
    class PartsSet {
    public:
        /// The category of the parts set, which selects how its files are processed.
        virtual s32 getPartsType() const = 0;
        /// The name used for the parts of this set when no parts file is found.
        virtual const char* getDefaultPartsName() const = 0;
        /// The size of the data this parts set needs.
        virtual s32 getBufferSize() const = 0;

        virtual const char* getPartsSetName() const = 0;
        virtual const char* getPartsSetPath() const = 0;
        virtual const char* getModelName() const = 0;

        /// The extension of the parts files of this set.
        virtual const char* getExtension() const = 0;

        /// True if \a filename with the extension \a extension matches this set.
        virtual bool checkFile(const sead::SafeString& filename, const sead::SafeString& extension,
                               u32 extension_hash) const = 0;
        /// True if \a filename with the extension \a extension matches this set.
        virtual bool checkPartsFile(const sead::SafeString& filename,
                                    const sead::SafeString& extension,
                                    u32 extension_hash) const = 0;

        /// The number of parts this set creates for a matching parts file.
        virtual s32 getPartsNum() const = 0;
        /// Fills the second name of the \a index-th part loaded from a parts file.
        virtual void makePartName(sead::BufferedSafeString* out, s32 index) const = 0;
        /// The number of parts this set creates when no parts file is found.
        virtual s32 getDefaultPartsNum() const = 0;
        /// Fills the second name of the \a index-th default part.
        virtual void makeDefaultPartName(sead::BufferedSafeString* out, s32 index) const = 0;

        virtual void interpolate(const Parts* a, const Parts* b, f32 t) const;
        virtual void preprocess() const;
        virtual void postprocess() const;
        virtual void prepareBinary() const;
        virtual void releaseBinary() const;
        virtual void setup(const Parts* parts, const sead::SafeString& name) const;
        virtual bool save(sead::BufferedSafeString* dst, const Parts* parts,
                          const sead::SafeString& name) const;
        virtual ~PartsSet();

    protected:
        friend class ModelSceneEnv;

        u8 _08[8];                           // 0x08
        s32 mType;                           // 0x10
        PartsBinary* mBinary;                // 0x18
        sead::OffsetList<PartsNode> mParts;  // 0x20
        ModelScene* mScene;                  // 0x38
        sead::FixedSafeString<64> mName;     // 0x40
    };
    KSYS_CHECK_SIZE_NX150(PartsSet, 0x98);

    /// A parts set that is loaded from a binary file.
    class PartsSetUserBin : public PartsSet {
    public:
        ~PartsSetUserBin();

        void setExtension(const sead::SafeString& extension);

    private:
        friend class ModelSceneEnv;

        sead::FixedSafeString<64> mExtension;  // 0x98
        u32 mExtensionHash;                    // 0xf0
        sead::FixedSafeString<64> mBinName;    // 0xf8
        u32 mBinNameHash;                      // 0x150
        u32 mAlignment;                        // 0x154
        bool mIsEnabled;                       // 0x158
    };

    /// A parts set that is loaded from a string.
    class PartsSetUserStr : public PartsSet {
    public:
        ~PartsSetUserStr();
    };

    /// The data and name of the user binary parts set that the applied environment set uses.
    struct UserBinarySlot {
        const void* mData;  // 0x00
        u32 mSize;          // 0x08
        const char* mName;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(UserBinarySlot, 0x18);

    /// A resource file the environment loaded, used to detect changes to the file on disk.
    struct ResourceInfo : sead::ListNode {
        ResourceInfo(sead::Heap* heap, const sead::SafeString& path);

        sead::HeapSafeString mPath;  // 0x10
        u64 mFileTime;               // 0x28
        bool mIsFileTimeValid;       // 0x30
        u8 _31[7];                   // 0x31
        DataSet* mDataSet;           // 0x38
    };
    KSYS_CHECK_SIZE_NX150(ResourceInfo, 0x40);

    /// One environment map of the scene and the texture data it is built from.
    struct EnvMap {
        agl::TextureSampler mSampler;   // 0x00
        agl::TextureData mTextureData;  // 0x170
        /// The index the map was set with.
        u32 mIndex;  // 0x298
        /// True while the map holds a texture.
        bool mIsValid;  // 0x29c
    };
    KSYS_CHECK_SIZE_NX150(EnvMap, 0x2a0);

    /// One part of an environment parts set.
    struct Parts {
        enum Flag : u8 {
            /// The first part of parts type 0.
            Flag_First = 1 << 0,
            /// The parts were built from the environment archive.
            Flag_Loaded = 1 << 1,
            /// The parts were created as a fallback for a file that is not in the archive.
            Flag_Fallback = 1 << 2,
            /// The parts were created for an environment-set reference that has no parts file.
            Flag_EnvSetReference = 1 << 3,
            /// The parts were built from the converted parts array of the environment parameter
            /// archive and their name has an extension.
            Flag_Convert = 1 << 4,
        };

        DataSet* mDataSet;                      // 0x00
        sead::FixedSafeString<128> mName;       // 0x08
        sead::FixedSafeString<64> mSecondName;  // 0xa0
        u8 mFlags;                              // 0xf8
        /// True while the parts are referenced by an environment set.
        bool mIsReferenced;  // 0xf9
        u8 _fa[6];           // 0xfa
        const void* mData;   // 0x100
        u32 mDataSize;       // 0x108
        s32 mIndex;          // 0x10c
    };
    KSYS_CHECK_SIZE_NX150(Parts, 0x110);

    /// One environment set built from the environment parameter archive.
    struct EnvSet {
        /// True once the set has been built.
        bool mIsValid;                    // 0x00
        u8 _01[7];                        // 0x01
        sead::FixedSafeString<64> mName;  // 0x08
        /// The parts set the set was matched to, or -1.
        s32 mPartsSetIndex;  // 0x60
        u8 _64[4];           // 0x64
        /// The parts of each parts set type the set applies.
        Parts* mParts[cPartsSetTypeNum];  // 0x68
    };
    KSYS_CHECK_SIZE_NX150(EnvSet, 0x1e8);

    /// The argument of the callback invoked when an environment set is applied.
    struct ApplyCallbackArg {
        ModelScene* mModelScene;  // 0x00
        u32 mEnvSetIndex;         // 0x08
        u32 mDataSetIndex;        // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(ApplyCallbackArg, 0x10);

    /// The data set of a single environment archive.
    struct DataSet {
        u8 _00[0x98];                         // 0x00
        sead::PtrArray<PartsSet> mPartsSets;  // 0x98
        u8 _a8[0x258 - 0xa8];                 // 0xa8
        /// The user binary parts sets, indexed by the slot they were pushed for.
        sead::PtrArray<PartsSetUserBin> mUserBinaryPartsSets;  // 0x258
        u8 _268[0x288 - 0x268];                                // 0x268
        PartsSet* mPartsSetsByType[cPartsSetTypeNum];          // 0x288
        ModelResource* mModelResource;                         // 0x408
        sead::Buffer<sead::SafeString> mTextureNames;          // 0x410
        sead::Buffer<agl::TextureSampler> mTextureSamplers;    // 0x420
        s32 mTextureCount;                                     // 0x430
        u8 _434[4];                                            // 0x434
        /// The environment sets built from the environment parameter archive.
        sead::Buffer<EnvSet> mEnvSetBuffer;  // 0x438
        /// The environment sets of mEnvSetBuffer, in build order.
        sead::Buffer<EnvSet*> mEnvSets;  // 0x448
        /// The number of environment sets that have been built.
        s32 mBuiltEnvSetCount;  // 0x458
        u8 _45c[4];             // 0x45c
        /// The parts that were built from the converted parts array.
        sead::OffsetList<PartsNode> mConvertParts;  // 0x460
        /// The parts that were built from the environment parameter archive.
        sead::OffsetList<PartsNode> mEnvSetParts;  // 0x478
        /// The index of the environment set applied to this data set, or -1.
        s32 mAppliedEnvSetIndex;  // 0x490
        u8 _494[4];               // 0x494
        /// The binary the environment was loaded from.
        void* mFileData;  // 0x498
        u32 mFileSize;    // 0x4a0
        u8 _4a4[4];       // 0x4a4
        /// The full path the environment file was loaded from.
        sead::FixedSafeString<260> mFilename;  // 0x4a8
        /// The directory of the environment file path.
        sead::SafeString mDirectory;  // 0x5c0
        /// The file name of the environment file path.
        sead::SafeString mFileName;  // 0x5d0
        u8 _5e0[0x10];               // 0x5e0
    };
    KSYS_CHECK_SIZE_NX150(DataSet, 0x5f0);

    struct InitializeArg;

    /// Looks up the keys and names of the environment objects the area environment of the scene
    /// is built from. The scene's managers provide the actual data.
    class AreaEnvGetter {
    public:
        /// The label of the principal parameter of the environment type \a type.
        virtual const char* getLabel(u32 type) const;
        /// True if the environment type \a type consists of environment object sets.
        virtual bool isComposite(u32 type) const;
        /// True if the environment type \a type depends on the view.
        virtual bool isViewDependence(u32 type) const;
        /// True if the \a index-th entry of the environment type \a type exists.
        virtual bool checkCompositeState(u32 type, u32 index) const;
        /// True if the \a index-th entry of the environment type \a type has more than \a state
        /// sub entries.
        virtual bool checkCompositeState(u32 type, u32 index, u32 state) const;

        /// The number of environment objects that make up the environment type \a type.
        virtual s32 getIndividualNum(u32 type) const;
        /// The key of the \a index-th environment object that makes up \a type.
        virtual s32 getIndividualKey(u32 type, u32 index) const;
        /// The key of the environment object named \a name that makes up \a type, or -1 when
        /// there is no such object.
        virtual s32 getIndividualKey(u32 type, const sead::SafeString& name) const;
        /// The name of the \a index-th environment object that makes up \a type, or "" when
        /// there is no such object.
        virtual const char* getIndividualKeyToName(u32 type, u32 index) const;

        /// The number of principal entries of the environment type \a type.
        virtual s32 getPrincipalNum(u32 type) const;
        /// The key of the \a index-th principal entry of \a type.
        virtual s32 getPrincipalKey(u32 type, u32 index) const;
        /// The key of the principal entry of \a type named \a name, or -1 when there is no such
        /// entry.
        virtual s32 getPrincipalKey(u32 type, const sead::SafeString& name) const;
        /// The name of the \a index-th principal entry of \a type.
        virtual const char* getPrincipalKeyToName(u32 type, u32 index) const;

        /// The number of accessory entries of the \a index-th principal entry of \a type.
        virtual s32 getAccessoryNum(u32 type, u32 index) const;
        /// The key of the \a sub_index-th accessory entry, or -1 when there is no such entry.
        virtual s32 getAccessoryKey(u32 type, u32 index, u32 sub_index) const;
        /// The key of the accessory entry named \a name of the \a index-th principal entry of
        /// \a type, or -1 when there is no such entry.
        virtual s32 getAccessoryKey(u32 type, u32 index, const sead::SafeString& name) const;
        /// The name of the \a sub_index-th accessory entry.
        virtual const char* getAccessoryKeyToName(u32 type, u32 index, u32 sub_index) const;

    private:
        /// The indices of the environment types in mLabelParams.
        enum TypeIndex {
            cTypeBloom = 0x00,
            cTypeDof = 0x01,
            cTypeEnvObjSet = 0x13,
            cTypeLightMap = 0x14,
            cTypeEnvMap = 0x1b,
        };

        ModelSceneEnv* mEnv;  // 0x08

        /// The parameter objects the labels of the principal parameters of the environment types
        /// are taken from, indexed by the type indices above.
        const ksys::res::GParamListObject* mLabelParams[0x30];  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(AreaEnvGetter, 0x190);

    ModelSceneEnv();
    ~ModelSceneEnv();

    /// Returns the index of the environment set with the given name in the given data set, or
    /// -1 if there is no such environment set.
    s32 searchEnvSetIndex(const sead::SafeString& name, u32 data_set_index) const;
    /// Applies the environment set with the given index from the given data set.
    void applyEnvSetFromIndex(u32 env_set_index, bool apply, u32 data_set_index);

    /// Sets the environment map the scene is drawn with from \a texture, or selects a default
    /// sampler when \a texture is null.
    void setEnvMap(const nn::gfx::ResTexture* texture, u32 index);
    u32 getEnvMapIndex() const { return mEnvMap.mIndex; }
    /// Sets the environment map the snapshot pass of the background is drawn with.
    void setSnapshotEnvMap(const nn::gfx::ResTexture* texture, u32 index);

    /// Sets the area environment of the scene from the model \a model.
    void setAreaEnv(const nn::g3d::ResModel* model);

    /// Registers or updates the user binary parts set of the given \a slot.
    void pushUserBinarySlot(s32 slot, const sead::SafeString& extension, u32 alignment,
                            bool enabled, const sead::SafeString& name, u32 data_set_index);
    /// Returns the binary the applied environment set uses for the parts set of the given \a slot.
    UserBinarySlot getApplyUserBinarySlot(u32 slot, u32 data_set_index) const;

    /// Checks the environment files for changes and reloads the ones that changed.
    void calc();

    void drawDebug(agl::DrawContext* draw_context, const ModelSceneContext& context) const override;

    /// The scene this environment belongs to.
    ModelScene* mModelScene;  // 0x250

private:
    friend class ModelScene;

    /// Builds the parts of the data set from the files in \a archive.
    void buildPartsSet(DataSet* data_set, sead::ArchiveRes* archive, sead::Heap* heap);
    /// Builds the parts of the data set from the converted parts array of the environment
    /// parameter archive.
    void buildConvertPartsSet(DataSet* data_set, const agl::utl::ResParameterArchive& archive);
    /// Allocates a part of the data set from the parts pool.
    Parts* allocateParts(DataSet* data_set);
    /// Looks up the parts set and the parts that have the given names, considering only the parts
    /// sets whose type is at least \a index.
    bool getParts(PartsSet** out_set, Parts** out_parts, DataSet* data_set,
                  const sead::SafeString& name, const sead::SafeString& second_name,
                  const sead::SafeString& default_parts_name, u32 index) const;
    /// True if the data set has parts that match the given names.
    bool checkMissingParts(const DataSet* data_set, const sead::SafeString& name,
                           const sead::SafeString& second_name) const;
    /// Builds the environment sets of the data set from the environment parameter archive.
    void buildEnvSet(DataSet* data_set, const agl::utl::ResParameterArchive& archive);
    /// Updates which parts are referenced by the environment sets of the data sets.
    void updateReferenceInfo();
    /// Loads the environment stored in binary \a data into the data set.
    void loadBinaryImpl(DataSet* data_set, const void* data, u64 size, sead::Heap* heap);
    /// Releases the resources the data set allocated, when \a free is true.
    void freeResource(DataSet* data_set, bool free);
    /// Looks up the environment binary in \a archive; returns true when one was found.
    static bool searchEnvBinary(const void** out_data, u32* out_size, sead::ArchiveRes* archive);

    /// Clears the data set, freeing its resources when \a free is true.
    void clearImpl(DataSet* data_set, bool free);
    /// Splits \a filename into the directory and file name of the data set and stores them.
    void setFilenameImpl(DataSet* data_set, const sead::SafeString& filename);
    /// Loads the environment file \a filename into the data set.
    bool load_(DataSet* data_set, const sead::SafeString& filename, const sead::SafeString& arg,
               bool set_filename);
    /// Returns the data set whose environment file changed, or null when none did.
    DataSet* checkUpdate() const;

    /// Returns the data set with the given index, or the first data set when it is out of range.
    DataSet* getDataSet(u32 index) const {
        if (index < static_cast<u32>(mNumDataSets))
            return &mDataSets[static_cast<s32>(index)];
        return mDataSets;
    }
    /// Returns the environment set with the given index, or the first one when it is out of range.
    EnvSet& getEnvSet(DataSet* data_set, u32 index) const {
        EnvSet* env_sets = data_set->mEnvSetBuffer.getBufferPtr();
        if (index < static_cast<u32>(data_set->mEnvSetBuffer.size()))
            return env_sets[index];
        return env_sets[0];
    }

    /// The LOD clamp the environment map samplers are set up with.
    u32 mEnvMapLodClampMax;  // 0x258
    u8 _25c[4];              // 0x25c
    /// The texture sampler of the environment map the scene is drawn with; setEnvMap selects
    /// the sampler of the view's environment map or a default sampler.
    const agl::TextureSampler* mEnvMapSampler;  // 0x260
    /// The environment map of the scene.
    EnvMap mEnvMap;  // 0x268
    /// The texture sampler that the snapshot pass of the background is drawn with.
    const agl::TextureSampler* mSnapshotTextureSampler;  // 0x508
    /// The environment map the snapshot pass of the background is drawn with.
    EnvMap mSnapshotEnvMap;  // 0x510
    u8 _7b0[0xb40 - 0x7b0];  // 0x7b0
    /// True while the resources of a data set are freed when it is loaded again.
    bool mFreeResource;      // 0xb40
    u8 _b41[0xb80 - 0xb41];  // 0xb41
    /// The head of the free list of the parts nodes.
    PartsNode* mFreePartsNodes;  // 0xb80
    u8 _b88[0xb90 - 0xb88];      // 0xb88
    /// The number of parts nodes that are currently in use.
    s32 mPartsNodeCount;  // 0xb90
    u8 _b94[4];           // 0xb94
    /// The data sets of the scene's environment.
    s32 mNumDataSets;        // 0xb98
    u8 _b9c[4];              // 0xb9c
    DataSet* mDataSets;      // 0xba0
    u8 _ba8[0xbb8 - 0xba8];  // 0xba8
    /// The parts that are currently applied for each parts set type.
    Parts* mAppliedParts[cPartsSetTypeNum];  // 0xbb8
    /// The alignment the environment files are loaded with.
    s32 mFileAlignment;  // 0xd38
    u8 _d3c[4];          // 0xd3c
    /// The callback invoked when an environment set is applied.
    sead::IDelegate1<const ApplyCallbackArg&>* mApplyCallback;  // 0xd40
    /// The number of times an environment set has been applied.
    s32 mApplyCount;  // 0xd48
    /// True while the environment checks its files for changes.
    bool mIsCheckUpdateEnabled;  // 0xd4c
    u8 _d4d[3];                  // 0xd4d
    /// The resource files the environment loaded, used to detect changes to them on disk.
    sead::OffsetList<ResourceInfo> mResources;  // 0xd50
    /// The interval in milliseconds between checks for changed environment files.
    u32 mCheckIntervalMs;  // 0xd68
    /// The maximum number of resources checked per update.
    s32 mCheckMaxCount;  // 0xd6c
    /// The tick of the last check for changed environment files.
    u64 mLastCheckTick;  // 0xd70
    /// The resource the next check starts at.
    mutable s32 mCheckCursor;  // 0xd78
    u8 _d7c[4];                // 0xd7c
    sead::Heap* mHeap;         // 0xd80
    u8 _d88[0x1158 - 0xd88];   // 0xd88
};
KSYS_CHECK_SIZE_NX150(ModelSceneEnv, 0x1158);

}  // namespace gsys
