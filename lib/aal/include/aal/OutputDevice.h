#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/InteriorType.h"
#include "aal/OutputMode.h"
#include "aal/SpeakerChannel.h"

namespace sead {
class DrawContext;
class Heap;
class TextWriter;
}  // namespace sead

namespace aal {

class FinalFxCtrl;
class FinalOutputMeasure;
class Interior;
class InteriorSet;
class VirtualSurroundCtrl;

/// Base class of the audio output devices. Only the members needed by decompiled code are modelled.
class OutputDevice : public sead::hostio::Node {
public:
    OutputDevice();

    // The destructor's vtable slots follow the getters in the original binary, so the declaration
    // order below is what keeps the virtual dispatch slots identical.
    virtual VirtualSurroundCtrl* getVirtualSurroundCtrl() const;
    virtual FinalFxCtrl* getFinalFxCtrl() const;
    virtual FinalOutputMeasure* getFinalOutputMeasure() const;
    virtual ~OutputDevice();
    virtual void calc();
    virtual void drawInformation(sead::DrawContext* draw_context,
                                 sead::TextWriter* text_writer) const;

    s32 getNumOfInteriorMax() const;
    void initializeInterior(const sead::Buffer<InteriorType>& stereo_interiors,
                            const sead::Buffer<InteriorType>& surround_interiors, sead::Heap* heap);
    void changeInterior(OutputMode mode);

    /// Returns the interior selected by @a interior_num, or null when it is not available.
    Interior* getCurrentInterior(int interior_num) const;
    /// Returns the angle index of @a channel for @a interior_num, or zero when it is not available.
    s32 getSpeakerChannelAngleIdx(SpeakerChannel channel, int interior_num) const;

    InteriorSet* mInteriorSet;  // 0x08
    InteriorSet* _10;           // 0x10
    InteriorSet* _18;           // 0x18
    f32 mVolumeScale;           // 0x20
    void* _28;                  // 0x28
    void* _30;                  // 0x30
};

}  // namespace aal
