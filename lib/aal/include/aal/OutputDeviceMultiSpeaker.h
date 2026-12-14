#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FinalOutputMeasure.h"
#include "aal/OutputDevice.h"

namespace sead {
class DrawContext;
class Heap;
class TextWriter;
}  // namespace sead

namespace aal {

class FinalFxCtrl;

/// The multi-speaker output device used for the TV (surround) output.
class OutputDeviceMultiSpeaker : public OutputDevice {
public:
    OutputDeviceMultiSpeaker();
    ~OutputDeviceMultiSpeaker() override;

    void initializeFinalFxCtrl(DeviceType device, sead::Heap* heap);
    void initializeFinalOutputMeasure(DeviceType device, FinalOutputMeasure::InitializeArg arg,
                                      sead::Heap* heap);

    FinalFxCtrl* getFinalFxCtrl() const override;
    FinalOutputMeasure* getFinalOutputMeasure() const override;
    void calc() override;
    void drawInformation(sead::DrawContext* draw_context,
                         sead::TextWriter* text_writer) const override;

private:
    FinalFxCtrl* mFinalFxCtrl;                // 0x28
    FinalOutputMeasure* mFinalOutputMeasure;  // 0x30
};
KSYS_CHECK_SIZE_NX150(OutputDeviceMultiSpeaker, 0x38);

}  // namespace aal
