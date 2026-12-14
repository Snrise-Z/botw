#include "aal/UnitDistanceCurveXmlWriter.h"

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "aal/AttenuationXml.h"
#include "aal/UnitDistanceCurve.h"
#include "aal/XmlUtil.h"

namespace aal {

UnitDistanceCurveXmlWriter::UnitDistanceCurveXmlWriter(sead::XmlDocument* document)
    : mDocument(document) {}

// NON_MATCHING: identical logic, but the compiler spills the loop index and lays out the loop body
// blocks differently (register allocation / block ordering); no semantic difference.
void UnitDistanceCurveXmlWriter::write(const UnitDistanceCurve& curve, sead::Heap* heap) {
    sead::XmlElement* root = mDocument->getRootElement();
    root->setName("UnitDistanceCurve");

    for (s32 i = 0; i < 7; ++i) {
        const char* name = AttenuationXml::UnitDistanceCurveElmType::text_(i);
        switch (i) {
        case AttenuationXml::UnitDistanceCurveElmType::CurveType:
            XmlUtil::addString(root, name,
                               UnitDistanceCurve::CurveType::text_(curve.getCurveType()), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::StartValue:
            XmlUtil::addF32(root, name, curve.getStartValue(), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::EndValue:
            XmlUtil::addF32(root, name, curve.getEndValue(), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::HoldDistance:
            XmlUtil::addF32(root, name, curve.getHoldDistance(), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::UnitDistance:
            XmlUtil::addF32(root, name, curve.getUnitDistance(), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::DecayRatio:
            XmlUtil::addF32(root, name, curve.getDecayRatio(), heap);
            break;
        case AttenuationXml::UnitDistanceCurveElmType::CullingStartDistance:
            XmlUtil::addF32(root, name, curve.getCullingStartDistance(), heap);
            break;
        }
    }
}

bool UnitDistanceCurveXmlWriter::saveToHostFile(const sead::SafeString& path, sead::Heap* heap,
                                                bool flag) {
    return false;
}

}  // namespace aal
