#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
class XmlDocument;
}  // namespace sead

namespace aal {

class CustomCurve;

/// Writes a CustomCurve to a sead XML document.
class CustomCurveXmlWriter {
public:
    explicit CustomCurveXmlWriter(sead::XmlDocument* document);

    void write(const CustomCurve& curve, sead::Heap* heap);

    bool saveToHostFile(const sead::SafeString& path, sead::Heap* heap, bool flag);

private:
    sead::XmlDocument* mDocument;  // 0x00
};

}  // namespace aal
