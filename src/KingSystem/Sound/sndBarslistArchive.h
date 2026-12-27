#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// Maps sound resource list names to the BARS files they reference.
class BarslistArchive {
public:
    BarslistArchive();
    virtual ~BarslistArchive();

    void loadRes(sead::Heap* heap);

    al::ByamlIter getBarslist(const sead::SafeString& name) const;
    s32 getNumFiles(const al::ByamlIter& list) const;

private:
    void loadBarslistInfo_(sead::Heap* heap);

    al::ByamlIter* mRoot = nullptr;
    res::Handle mHandle;
};
KSYS_CHECK_SIZE_NX150(BarslistArchive, 0x60);

}  // namespace ksys::snd
