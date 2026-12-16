#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// Parameters of the load that a JPEG texture resource was created from.
///
/// The class has not been decompiled in full yet: only the decode scale that
/// JpegTextureResource::getResolutionDenominator reads back is modelled. The load path precedes it,
/// which puts the scale at 0x60. Like the other load arguments it derives from ksys::TaskData, so
/// the loader can post it as a task parameter.
class JpegTextureLoadArg : public ksys::TaskData {
    SEAD_RTTI_OVERRIDE(JpegTextureLoadArg, TaskData)
public:
    virtual ~JpegTextureLoadArg() = default;

    sead::FixedSafeString<64> mPath;  // 0x08
    /// Decode scale factor: 8 decodes the image at one eighth of its size.
    s32 mResolutionDenominator = 8;  // 0x60
};
KSYS_CHECK_SIZE_NX150(JpegTextureLoadArg, 0x68);

}  // namespace ksys::res
