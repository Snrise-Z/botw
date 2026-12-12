#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResourcePath.h"
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::mii {

class Netfp;

extern sead::SafeArray<sead::SafeString, 4> s_rot_labels;

class ModelCreator final : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelCreator)
public:
    ModelCreator() = default;
    ~ModelCreator();

    struct Arg {
        int type;
    };

    const sead::SafeString& getActorName(const Arg& arg) const;

private:
    ksys::res::ResourcePath mPath;               // 0x28
    ksys::res::Handle mModelHandle;              // 0x48
    ksys::res::Handle mBntxHandle;               // 0x98
    Netfp* mNetfp = nullptr;                     // 0xe8
    al::ByamlIter* mConstructionInfo = nullptr;  // 0xf0
};
KSYS_CHECK_SIZE_NX150(ModelCreator, 0xf8);

}  // namespace ksys::mii
