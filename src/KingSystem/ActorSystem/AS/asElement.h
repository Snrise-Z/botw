#pragma once

#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/AS/asFrameCtrl.h"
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
    /// Looks up the animation named by the arguments and loads it into the element's slot; the
    /// base implementation does nothing.
    virtual void loadAnimation();
    /// Returns the index of the animation slot the element loaded, or -1 if it has none.
    virtual s32 getSlotIndex();
    /// Returns getSlotIndex() clamped so that it is never negative. Callers use the result as the
    /// index of the element's slot in the AS work table when they have no resource to take the
    /// index from.
    virtual s32 getIndexOrDefault();
    /// Initializes the element from the arguments: SelectorBase builds the child list from the
    /// resource and EventFlagSelector parses its event flag list.
    virtual bool init(const InitArg& arg);
    /// Starts playing the element. Selectors pick a child and start it; the base implementation
    /// returns true.
    virtual bool start(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Advances the element. Selectors update the child they selected.
    virtual bool update(const InitArg& arg, res::ASResource* resource, f32 value) = 0;
    /// Plays the element: selectors dispatch it to the selected child and play containers forward
    /// it to every child.
    virtual void play(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Stores the frame the arguments carry on the element's work table slot.
    virtual void applyFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Applies the playback rate the arguments carry to the element's frame controller.
    virtual void applyRate(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Finishes the element's animation: the final value is stored on the work table slot and the
    /// animation is applied to the model so that the pose is kept. Play containers forward it to
    /// the child they are playing, after that child's events have been processed.
    virtual void finish();
    /// Updates the model from the element's animation. Leaf assets evaluate their animation here;
    /// containers forward it to the child they are playing.
    virtual void updateModel(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Resets the element's frame controller: the frame the arguments carry is applied and the
    /// start frame is recomputed from the current frame and the playback rate.
    virtual void resetFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the frame controller's frame; the two values the arguments carry are reduced to their
    /// fractional parts, i.e. wrapped into the 0..1 range, before they are applied.
    virtual void setFrame();
    /// Returns how far the element's animation has progressed (0..1), or -1 if that cannot be
    /// determined; the base implementation returns -1.
    virtual f32 getFrameProgress();
    /// Sets the playback rate of the element's frame controller.
    virtual void setRate(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the end frame of the element's frame controller.
    virtual void setEndFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Sets the loop start frame of the element's frame controller.
    virtual void setLoopStartFrame(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Clears the loop flag of the element's frame controller.
    virtual void clearLoop(const InitArg& arg, res::ASResource* resource);
    /// Called on the element when a sequence play container picks it to play, after isReady() and
    /// before its frame controller is fetched. The base implementation does nothing.
    virtual void onEnter(const InitArg& arg, res::ASResource* resource);
    /// Returns whether the element is ready to play; the base implementation returns true.
    virtual bool isReady(const InitArg& arg, res::ASResource* resource);
    /// Returns the frame controller of the element's work table slot. Leaf assets return the frame
    /// controller of the animation they loaded, falling back to a shared default object; the base
    /// implementation returns nullptr.
    virtual FrameCtrl* getFrameCtrl(const InitArg& arg, res::ASResource* resource);
    /// Returns the value the element keeps on its work table slot: a leaf asset stores its
    /// normalised playback rate there and a blender stores the value it blended from its two
    /// children.
    virtual f32 getSlotValue(const InitArg& arg, res::ASResource* resource);
    /// Returns whether the element's animation has finished; the base implementation returns false.
    virtual bool isFinished(const InitArg& arg, res::ASResource* resource);
    /// Adds the element's X position offset to the value the caller passes in.
    virtual void addOffsetX(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Adds the element's Y position offset to the value the caller passes in.
    virtual void addOffsetY(const InitArg& arg, res::ASResource* resource, f32 value);
    /// Returns the index of the child element to play next, or -1 if there is none. The candidate
    /// stored on the element's slot is only taken if its value beats the best value the caller has
    /// seen so far.
    virtual s32 getNextIndex();
    /// Returns the index of the material animation slot to play, or -1 if there is none.
    virtual s32 getMaterialAnmIndex(const InitArg& arg, res::ASResource* resource);
    /// Evaluates the element's bone animation at the current frame and returns whether that
    /// succeeded; the base implementation returns false.
    virtual bool calcBoneMatrix();
    /// Evaluates the element's bone animation at the frame the caller passes in and returns whether
    /// that succeeded; the base implementation returns false.
    virtual bool calcBoneMatrixAtFrame();
    /// Adds the element's position offset to the vector the caller passes in.
    virtual void addOffset();
    /// Stops the element and releases its work table slot: the selected children and the slot's
    /// frame controller state are cleared. Container elements forward it to the child they are
    /// playing first.
    virtual void stop(const InitArg& arg, res::ASResource* resource);
    /// Appends a debug description of the element to the string the caller passes in.
    virtual void appendDebugInfo();
    /// Processes the element's animation events; the base implementation returns false.
    virtual bool processEvents();
};

// The parameter lists of these virtuals are provisional: the original virtuals take varying
// combinations of the AS instance context, the element's resource and the values to apply, and most
// of the elements that would pin them down are not decompiled yet. The order of the slots and the
// return types are known from the base implementations and the overrides.

}  // namespace as
}  // namespace ksys
