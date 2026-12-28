#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Scene/Stage.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// Describes the stage that is being loaded and owns the data needed to run it.
///
/// The virtuals are the interface every concrete stage binder has to provide; the offsets of the
/// data they expose are specific to each binder. Only MainFieldDungeonStageBinder is decompiled so
/// far, so the other binders are not declared yet.
class StageBinder {
    SEAD_RTTI_BASE(StageBinder)

public:
    StageBinder();
    virtual ~StageBinder();

    /// Unloads the stage without discarding the binder and its stage arguments.
    void destroyStage();
    /// The stage belongs to the binder and can be null between loads.
    Stage* getStage() const;

    /// Identifies the kind of stage this binder describes.
    virtual s32 getType() const = 0;
    /// Sets the heap the binder's data is allocated from.
    virtual void setHeap(sead::Heap* heap) = 0;
    /// The binder-specific save slot number; -99 means "no slot".
    virtual s32 getSaveSlot() const = 0;
    /// Whether the binder has a save slot.
    virtual bool hasSaveSlotMaybe() const = 0;
    /// A map name; binders without one return an empty string.
    virtual const sead::SafeString& getMapName() const = 0;
    /// A map area; binders without one return an empty string.
    virtual const sead::SafeString& getMapArea() const = 0;
    /// The stage-select entry the stage was selected from; binders without one return an empty
    /// string.
    virtual const sead::SafeString& getStageSelectEntryName() const = 0;
    virtual s32 getStartType() const = 0;
    virtual bool isTriggeredByStageSelect() const = 0;

private:
    /* 0x08 */ Stage* mStage = nullptr;
};
KSYS_CHECK_SIZE_NX150(StageBinder, 0x10);

/// Creates and initialises the stage binder used for the title screen.
/// `is_triggered_by_stage_select` is stored on the binder and reported by
/// isTriggeredByStageSelect(); `show_logo` keeps the current fade type instead of setting the
/// title-screen fade.
/// The body (0x71007b8bec) has not been decompiled yet; only its signature is known.
void createTitleStageBinder(s32 is_triggered_by_stage_select, bool show_logo);

}  // namespace uking
