#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

namespace sead {
class DrawContext;
class TextWriter;
}  // namespace sead

namespace aal {

class FinalFxCtrl;
class FinalOutputMeasure;
class InteriorSet;
class VirtualSurroundCtrl;

/// Base class of the audio output devices. Only the members needed by decompiled code are modelled.
class OutputDevice : public sead::hostio::Node {
public:
    OutputDevice();
    virtual ~OutputDevice();

    virtual VirtualSurroundCtrl* getVirtualSurroundCtrl() const;
    virtual FinalFxCtrl* getFinalFxCtrl() const;
    virtual FinalOutputMeasure* getFinalOutputMeasure() const;
    virtual void calc();
    virtual void drawInformation(sead::DrawContext* draw_context,
                                 sead::TextWriter* text_writer) const;

    s32 getNumOfInteriorMax() const;

    InteriorSet* mInteriorSet;  // 0x08
    InteriorSet* _10;           // 0x10
    InteriorSet* _18;           // 0x18
    f32 mVolumeScale;           // 0x20
    void* _28;                  // 0x28
    void* _30;                  // 0x30
};

}  // namespace aal
