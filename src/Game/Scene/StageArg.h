#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace sead {
class DirectResource;
class Heap;
}  // namespace sead

namespace uking {

/// The stage argument that a StageBinder embeds and hands to Stage::init.
///
/// It carries the data the stage needs before it starts: the environment archive that is already
/// loaded for the stage and the heap the stage's resources are allocated from.
class StageArg {
    SEAD_RTTI_BASE(StageArg)

public:
    virtual ~StageArg() = default;

    virtual s32 getType() const;
    virtual s32 getStageType() const;
    virtual void setHeap(sead::Heap* heap);
    virtual s32 getSaveSlot() const;
    virtual const sead::SafeString& getMapName() const;
    virtual const sead::SafeString& getMapArea() const;
    virtual const sead::SafeString& getStageSelectEntryName() const;
    virtual s32 getStartType() const;
    virtual bool isTriggeredByStageSelect() const;

private:
    /* 0x08 */ sead::DirectResource* mArchive = nullptr;
    /* 0x10 */ sead::Heap* mHeap = nullptr;
};

}  // namespace uking
