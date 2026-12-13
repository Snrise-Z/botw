#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Polymorphic object owned by InfoData at 0x80. Its concrete type is not known: no decompiled
/// function creates or reads it, but ~InfoData deletes it, so it only needs a virtual destructor.
class InfoDataUnknownType {
public:
    virtual ~InfoDataUnknownType();
};
KSYS_CHECK_SIZE_NX150(InfoDataUnknownType, 0x8);

class InfoData {
    SEAD_SINGLETON_DISPOSER(InfoData)
    InfoData();
    virtual ~InfoData();

public:
    bool getEntry(al::ByamlIter* iter, const sead::SafeString& event_flow_name,
                  const sead::SafeString& entry_point);
    bool getSceneChangeEventTraverseLimit(const sead::SafeString& event_flow_name);
    void init(sead::Heap* heap);

private:
    void doInit(sead::Heap* heap, OverlayArena* arena);
    al::ByamlIter* mRootIter = nullptr;           // 0x28
    ksys::res::Handle mResHandle;                 // 0x30
    InfoDataUnknownType* mUnknownType = nullptr;  // 0x80
};
KSYS_CHECK_SIZE_NX150(InfoData, 0x88);

}  // namespace ksys::evt
