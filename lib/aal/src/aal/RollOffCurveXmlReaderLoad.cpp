#include "aal/RollOffCurveXmlReader.h"

#include "aal/DebugFileIOMgr.h"

namespace aal {

bool RollOffCurveXmlReader::loadSettingByXml_(const sead::SafeStringBase<char>& file_name,
                                              const sead::SafeStringBase<char>& label,
                                              sead::Heap* heap) {
    if (label.isEmpty()) {
        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = file_name;
        arg.mExtension = "aroc";
        arg.mDirectory = "aal_rolloff_curve";
        arg.mBaseName = "RollOffCurve";
    } else {
        sead::FixedSafeString<256> full_path(label);
        full_path.appendWithFormat("\\%s.%s", file_name.cstr(), "aroc");

        DebugFileIOMgr::DialogArg arg;
        arg.mFileName = file_name;
        arg.mExtension = "aroc";
        arg.mDirectory = "aal_rolloff_curve";
        arg.mBaseName = "RollOffCurve";
        arg.mPath = full_path;
    }

    return false;
}

}  // namespace aal
