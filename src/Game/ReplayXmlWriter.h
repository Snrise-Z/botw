#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/PadInputDevice.h"
#include "Game/ReplayFileDevice.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class ReplayXmlWriter;

void saveReplayXmlToFile(ReplayXmlWriter* writer);

/// Pad input device that records and writes replay data as XML.
class ReplayXmlWriter : public PadInputDevice, public ReplayFileDevice {
    SEAD_RTTI_OVERRIDE(ReplayXmlWriter, PadInputDevice)
public:
    ReplayXmlWriter() = default;
    ~ReplayXmlWriter() override;
};
KSYS_CHECK_SIZE_NX150(ReplayXmlWriter, 0x4f0);

}  // namespace uking
