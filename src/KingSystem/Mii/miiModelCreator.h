#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResourcePath.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelResource.h"

namespace al {
class ByamlIter;
}

namespace sead {
class Heap;
}

namespace gsys {
class ModelUnit;
}

namespace ksys::mii {

class Netfp;
class UMii;

extern sead::SafeArray<sead::SafeString, 4> s_rot_labels;

// Bone name tables used to attach the model units created by createUmiiModel.
extern sead::SafeArray<sead::SafeString, 9> s_boneNamesRace0;
extern sead::SafeArray<sead::SafeString, 4> s_boneNamesRace1;
extern sead::SafeArray<sead::SafeString, 3> s_boneNamesRace2;
extern sead::SafeArray<sead::SafeString, 4> s_boneNamesRace4;

// Shading model name builders for each UMii race. Implemented in another translation unit.
void makeShadingModelName0(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName1(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName2(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName3(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName4(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName5(sead::BufferedSafeString& out, const s32& index, const UMii& umii);
void makeShadingModelName6(sead::BufferedSafeString& out, const s32& index, const UMii& umii);

class ModelCreator final : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelCreator)
public:
    ModelCreator() = default;
    ~ModelCreator();

    struct Arg {
        int type;
    };

    void init(sead::Heap* heap);

    void stubbed();

    const sead::SafeString& getActorName(const Arg& arg) const;

    gsys::Model* createUmiiModel(UMii* umii, const sead::SafeString& name,
                                 gsys::ModelResource** resources,
                                 const gsys::Model::CreateArg& create_arg,
                                 sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);

private:
    void loadUMiiConstructionInfo(sead::Heap* heap);
    void loadUmiiBnetfp(sead::Heap* heap);

    gsys::Model* createUmiiModelRace0(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace1(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace2(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace3(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace4(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace5(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);
    gsys::Model* createUmiiModelRace6(UMii* umii, const sead::SafeString& name,
                                      gsys::ModelResource** resources,
                                      gsys::Model::CreateArg create_arg,
                                      sead::SafeArray<gsys::ModelUnit*, 9>& out, sead::Heap* heap);

    ksys::res::ResourcePath mPath;               // 0x28
    ksys::res::Handle mModelHandle;              // 0x48
    ksys::res::Handle mConstructionInfoHandle;   // 0x98
    Netfp* mNetfp = nullptr;                     // 0xe8
    al::ByamlIter* mConstructionInfo = nullptr;  // 0xf0
};
KSYS_CHECK_SIZE_NX150(ModelCreator, 0xf8);

}  // namespace ksys::mii
