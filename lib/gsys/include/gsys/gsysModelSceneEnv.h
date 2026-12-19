#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class GParamListObject;
}

namespace agl {
class TextureSampler;
}

namespace gsys {

class ModelScene;

/// The component that owns the scene's environment.
class ModelSceneEnv : public ModelSceneComponent {
public:
    class Parts;
    struct InitializeArg;
    struct ApplyCallbackArg;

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

    /// A set of environment parts. Parts sets that hold binary or string data are created as
    /// derived classes which override the processing steps below.
    class PartsSet {
    public:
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
        u8 _08[0x98 - 0x08];  // 0x08
    };

    /// A parts set that is loaded from a binary file.
    class PartsSetUserBin : public PartsSet {
    public:
        ~PartsSetUserBin();

        void setExtension(const sead::SafeString& extension);

    private:
        sead::FixedSafeString<64> mExtension;  // 0x98
        u32 mExtensionHash;                    // 0xf0
        sead::FixedSafeString<64> mBinName;    // 0xf8
        u32 mBinNameHash;                      // 0x150
    };

    /// A parts set that is loaded from a string.
    class PartsSetUserStr : public PartsSet {
    public:
        ~PartsSetUserStr();
    };

    ModelSceneEnv();
    ~ModelSceneEnv();

    /// Returns the index of the environment set with the given name in the given data set, or
    /// -1 if there is no such environment set.
    s32 searchEnvSetIndex(const sead::SafeString& name, u32 data_set_index) const;
    /// Applies the environment set with the given index from the given data set.
    void applyEnvSetFromIndex(u32 env_set_index, bool apply, u32 data_set_index);

    /// The scene this environment belongs to.
    ModelScene* mModelScene;  // 0x250

private:
    friend class ModelScene;

    u8 _258[0x508 - 0x258];  // 0x258
    /// The texture sampler that the snapshot pass of the background is drawn with.
    const agl::TextureSampler* mSnapshotTextureSampler;  // 0x508
    u8 _510[0x1158 - 0x510];                             // 0x510
};
KSYS_CHECK_SIZE_NX150(ModelSceneEnv, 0x1158);

}  // namespace gsys
