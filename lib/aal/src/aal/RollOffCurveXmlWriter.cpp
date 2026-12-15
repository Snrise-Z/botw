#include "aal/RollOffCurveXmlWriter.h"

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "aal/AttenuationXml.h"
#include "aal/RollOffCurve.h"
#include "aal/XmlUtil.h"

namespace aal {

RollOffCurveXmlWriter::RollOffCurveXmlWriter(sead::XmlDocument* document) : mDocument(document) {}

// NON_MATCHING: the compiler keeps the loop index in a register instead of spilling it and
// picks a different block order for the case bodies (register allocation / block ordering); the
// logic is otherwise identical.
void RollOffCurveXmlWriter::write(const RollOffCurve& curve, sead::Heap* heap) {
    sead::XmlElement* root = mDocument->getRootElement();
    root->setName("RollOffCurve");

    for (s32 i = 0; i < 7; ++i) {
        const char* name = AttenuationXml::RollOffCurveElmType::text_(i);
        switch (i) {
        case AttenuationXml::RollOffCurveElmType::RollOffModel:
            XmlUtil::addString(root, name, curve.getRollOffModel().text(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::RefDistance:
            XmlUtil::addF32(root, name, curve.getRefDistance(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::MaxDistance:
            XmlUtil::addF32(root, name, curve.getMaxDistance(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::RollOffFactor:
            XmlUtil::addF32(root, name, curve.getRollOffFactor(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::StartValue:
            XmlUtil::addF32(root, name, curve.getStartValue(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::IsIncreaseMode:
            XmlUtil::addBool(root, name, curve.isIncreaseMode(), heap);
            break;
        case AttenuationXml::RollOffCurveElmType::CullingStartDistance:
            XmlUtil::addF32(root, name, curve.getCullingStartDistance(), heap);
            break;
        }
    }
}

bool RollOffCurveXmlWriter::saveToHostFile(const sead::SafeStringBase<char>& file_name,
                                           sead::Heap* heap, bool flag) {
    return false;
}

}  // namespace aal
