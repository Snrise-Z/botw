#include "aal/CustomCurveXmlReader.h"

#include <prim/seadSafeString.h>

#include "aal/DebugFileIOMgr.h"

namespace aal {

bool CustomCurveXmlReader::loadSettingByXml_(const sead::SafeString& name,
                                             const sead::SafeString& path, sead::Heap* heap) {
    if (path.isEmpty()) {
        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = name;
        arg.mExtension = "actc";
        arg.mDirectory = "aal_custom_curve";
        arg.mBaseName = "CustomCurve";
    } else {
        sead::FixedSafeString<256> full_path(path);
        full_path.appendWithFormat("\\%s.%s", name.cstr(), "actc");

        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = name;
        arg.mExtension = "actc";
        arg.mDirectory = "aal_custom_curve";
        arg.mBaseName = "CustomCurve";
        arg.mPath = full_path;
    }

    return false;
}

}  // namespace aal
