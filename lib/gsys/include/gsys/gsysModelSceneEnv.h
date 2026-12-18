#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "gsys/gsysModelSceneComponent.h"

namespace sead {
class Heap;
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
    class AreaEnvGetter;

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
