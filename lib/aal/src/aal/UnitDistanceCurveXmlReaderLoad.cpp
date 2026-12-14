#include "aal/UnitDistanceCurveXmlReader.h"

#include "aal/DebugFileIOMgr.h"

namespace aal {

bool UnitDistanceCurveXmlReader::loadSettingByXml_(const sead::SafeString& name,
                                                   const sead::SafeString& path, sead::Heap* heap) {
    if (path.isEmpty()) {
        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = name;
        arg.mExtension = "audc";
        arg.mDirectory = "aal_unit_distance_curve";
        arg.mBaseName = "UnitDistanceCurve";
    } else {
        sead::FixedSafeString<256> full_path(path);
        full_path.appendWithFormat("\\%s.%s", name.cstr(), "audc");

        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = name;
        arg.mExtension = "audc";
        arg.mDirectory = "aal_unit_distance_curve";
        arg.mBaseName = "UnitDistanceCurve";
        arg.mPath = full_path;
    }

    return false;
}

}  // namespace aal
