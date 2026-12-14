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
    Interior* getCurrentInterior(int index) const;
    void initializeInterior(const sead::Buffer<InteriorType>& stereo_interiors,
                            const sead::Buffer<InteriorType>& surround_interiors, sead::Heap* heap);
    void changeInterior(OutputMode mode);
    void setInteriorSize(f32 size);
    s32 getSpeakerChannelAngleIdx(SpeakerChannel channel, int index) const;

    InteriorSet* mInteriorSet;          // 0x08
    InteriorSet* mSurroundInteriorSet;  // 0x10
    InteriorSet* mStereoInteriorSet;    // 0x18
    f32 mVolumeScale;                   // 0x20
};
KSYS_CHECK_SIZE_NX150(OutputDevice, 0x28);

}  // namespace aal
