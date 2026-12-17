#pragma once

#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class Actor;
}  // namespace act

namespace res {
class AS;
class ASResource;
}  // namespace res

namespace as {

/// Base class for the elements that make up an animation sequence.
class Element {
    SEAD_RTTI_BASE(Element)
public:
    /// Context passed to the element factories and constructors.
    struct InitArg {
        void* _0;           // 0x00
        sead::Heap* heap;   // 0x08
        res::AS* resource;  // 0x10
        act::Actor* actor;  // 0x18
    };

    Element();
    virtual ~Element() = default;

    /// Returns the element's animation frame.
    virtual f32 getFrame();
    /// Looks up an animation by name and sets up its frame range.
    virtual void loadAnimation();
    /// Returns the element's slot index, or -1 if it has none.
    virtual s32 getSlotIndex();
    /// Like getSlotIndex(), but clamped so that the result is never negative.
    virtual s32 getIndexOrDefault();
    /// Initializes the element from its resource. SelectorBase builds the child list and
    /// EventFlagSelector parses its event flag list.
    virtual bool init(const InitArg& arg);
    /// Starts the element. Selectors use it to select a child and start it.
    virtual bool start(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Advances the element.
    virtual bool update(const InitArg& arg, res::ASResource* resource, f32 value) = 0;
    /// Plays the element. Selectors dispatch it to the selected child; play containers forward it
    /// to every child.
    virtual void play(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Applies the frame carried by @a arg to the element's animation.
    virtual void applyFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Applies the rate carried by @a arg to the element's animation.
    virtual void applyRate(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Finishes the element.
    virtual void finish();
    /// Applies the element's animation to the model.
    virtual void updateModel(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Resets the element's animation frame.
    virtual void resetFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the element's animation frame.
    virtual void setFrame();
    /// Returns the element's frame progress.
    virtual f32 getFrameProgress();
    /// Sets the animation rate.
    virtual void setRate(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the animation end frame.
    virtual void setEndFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the animation loop start frame.
    virtual void setLoopStartFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Clears the animation loop flag.
    virtual void clearLoop(const InitArg& arg, res::ASResource* resource);
    /// Lifecycle hook; the base implementation does nothing.
    virtual s64 onLeave(const InitArg& arg, res::ASResource* resource);
    /// Returns whether the element is ready to play; the base implementation returns true.
    virtual bool isReady(const InitArg& arg, res::ASResource* resource);
    /// Returns the element's animation, or nullptr.
    virtual void* getAnimation(const InitArg& arg, res::ASResource* resource);
    /// Returns the element's blend factor.
    virtual f32 getBlendFactor(const InitArg& arg, res::ASResource* resource);
    /// Returns whether the element has finished.
    virtual bool isFinished(const InitArg& arg, res::ASResource* resource);
    /// Adds one of the resource's offsets to @a value.
    virtual void addOffsetX(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Adds one of the resource's offsets to @a value.
    virtual void addOffsetY(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Returns the index of the next animation slot to play, or -1.
    virtual s64 getNextIndex();
    /// Returns the material animation slot index, or -1.
    virtual s64 getMaterialAnmIndex(const InitArg& arg, res::ASResource* resource);
    /// Calculates a bone matrix.
    virtual bool calcBoneMatrix();
    /// Calculates a bone matrix at the given frame.
    virtual s64 calcBoneMatrixAtFrame();
    /// Adds a scaled position offset to the given vector.
    virtual void addOffset();
    /// Stops the element.
    virtual void stop(const InitArg& arg, res::ASResource* resource);
    /// Appends debug information about the element to the string.
    virtual void appendDebugInfo();
    /// Processes the element's animation events.
    virtual bool processEvents();
};

// The parameter lists of these virtuals are provisional: only the order and the return types
// matter until the base classes are decompiled.

}  // namespace as
}  // namespace ksys
