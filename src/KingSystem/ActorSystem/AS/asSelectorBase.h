#pragma once

#include "KingSystem/ActorSystem/AS/asElement.h"

namespace ksys::as {

/// Base class for the selectors. Manages the list of child elements.
class SelectorBase : public Element {
    SEAD_RTTI_OVERRIDE(SelectorBase, Element)
public:
    SelectorBase();
    ~SelectorBase() override;

    bool init(const InitArg& arg) override;
    bool update(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void play(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void applyFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void applyRate(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void finish() override;
    void updateModel(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void resetFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void setFrame() override;
    void setRate(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void setEndFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void setLoopStartFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void clearLoop(const InitArg& arg, res::ASResource* resource) override;
    void onEnter(const InitArg& arg, res::ASResource* resource) override;
    bool isReady(const InitArg& arg, res::ASResource* resource) override;
    FrameCtrl* getFrameCtrl(const InitArg& arg, res::ASResource* resource) override;
    f32 getSlotValue(const InitArg& arg, res::ASResource* resource) override;
    bool isFinished(const InitArg& arg, res::ASResource* resource) override;
    void addOffsetX(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void addOffsetY(const InitArg& arg, res::ASResource* resource, f32 value) override;
    s32 getNextIndex() override;
    s32 getMaterialAnmIndex(const InitArg& arg, res::ASResource* resource) override;
    bool calcBoneMatrixAtFrame() override;
    void addOffset() override;
    void stop(const InitArg& arg, res::ASResource* resource) override;
    void appendDebugInfo() override;

private:
    u32 mNumChildren = 0;        // 0x08
    void** mChildren = nullptr;  // 0x10
};

}  // namespace ksys::as
