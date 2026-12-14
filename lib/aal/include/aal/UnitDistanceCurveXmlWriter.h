#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
class XmlDocument;
}  // namespace sead

namespace aal {

class UnitDistanceCurve;

/// Writes a UnitDistanceCurve to a sead XML document.
class UnitDistanceCurveXmlWriter {
public:
    explicit UnitDistanceCurveXmlWriter(sead::XmlDocument* document);

    void write(const UnitDistanceCurve& curve, sead::Heap* heap);

    bool saveToHostFile(const sead::SafeString& path, sead::Heap* heap, bool flag);

private:
    sead::XmlDocument* mDocument;  // 0x00
};

}  // namespace aal
