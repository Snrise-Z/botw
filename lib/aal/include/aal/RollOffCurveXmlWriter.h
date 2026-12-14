#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
class XmlDocument;
}  // namespace sead

namespace aal {

class RollOffCurve;

/// Writes a roll-off curve to an XML document.
class RollOffCurveXmlWriter {
public:
    RollOffCurveXmlWriter(sead::XmlDocument* document);

    void write(const RollOffCurve& curve, sead::Heap* heap);
    bool saveToHostFile(const sead::SafeStringBase<char>& file_name, sead::Heap* heap, bool flag);

private:
    sead::XmlDocument* mDocument;  // 0x00
};

}  // namespace aal
