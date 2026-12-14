#include "aal/RollOffCurveXmlWriter.h"

namespace aal {

RollOffCurveXmlWriter::RollOffCurveXmlWriter(sead::XmlDocument* document) : mDocument(document) {}

bool RollOffCurveXmlWriter::saveToHostFile(const sead::SafeStringBase<char>& file_name,
                                           sead::Heap* heap, bool flag) {
    return false;
}

}  // namespace aal
