#include "aal/CustomCurveXmlWriter.h"

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "aal/AttenuationXml.h"
#include "aal/CustomCurve.h"
#include "aal/CustomCurveType.h"
#include "aal/XmlUtil.h"

namespace aal {

CustomCurveXmlWriter::CustomCurveXmlWriter(sead::XmlDocument* document) : mDocument(document) {}

// NON_MATCHING: the compiler keeps the loop index in a register instead of spilling it and lays
// out the loop body blocks differently (register allocation / block ordering); the logic is
// otherwise identical.
void CustomCurveXmlWriter::write(const CustomCurve& curve, sead::Heap* heap) {
    sead::XmlElement* root = mDocument->getRootElement();
    root->setName("CustomCurve");

    sead::XmlElement* segments = XmlUtil::addChild(root, "Segments", heap);
    for (auto& segment : curve.mSegments) {
        sead::XmlElement* element = XmlUtil::addChild(segments, "Segment", heap);
        for (s32 i = 0; i < 4; ++i) {
            const char* name = AttenuationXml::CustomCurveSegmentElmType::text_(i);
            switch (i) {
            case AttenuationXml::CustomCurveSegmentElmType::Pos:
                XmlUtil::addF32(element, name, segment.mPos, heap);
                break;
            case AttenuationXml::CustomCurveSegmentElmType::Value:
                XmlUtil::addF32(element, name, segment.mValue, heap);
                break;
            case AttenuationXml::CustomCurveSegmentElmType::Type:
                XmlUtil::addString(element, name, CustomCurveType::text(segment.mType), heap);
                break;
            case AttenuationXml::CustomCurveSegmentElmType::Coef:
                XmlUtil::addF32(element, name, segment.mCoef, heap);
                break;
            }
        }
    }
}

bool CustomCurveXmlWriter::saveToHostFile(const sead::SafeString& path, sead::Heap* heap,
                                          bool flag) {
    return false;
}

}  // namespace aal
