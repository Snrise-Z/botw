#include "aal/XmlUtil.h"

#include <prim/seadFormatPrint.h>
#include <stream/seadRamStream.h>

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "Game/seadXmlUtil.h"

namespace aal {

sead::XmlElement* XmlUtil::addChild(sead::XmlElement* element, const sead::SafeString& name,
                                    sead::Heap* heap) {
    return sead::XmlUtil::createBackChildAndSetupElement(element, name,
                                                         sead::SafeString::cEmptyString, heap);
}

void XmlUtil::addString(sead::XmlElement* element, const sead::SafeString& name,
                        const sead::SafeString& value, sead::Heap* heap) {
    sead::XmlUtil::createBackChildAndSetupElement(element, name, value, heap);
}

void XmlUtil::addF32(sead::XmlElement* element, const sead::SafeString& name, f32 value,
                     sead::Heap* heap) {
    sead::FixedSafeString<64> text;
    text.format("%f", value);
    sead::XmlUtil::createBackChildAndSetupElement(element, name, text, heap);
}

void XmlUtil::addBool(sead::XmlElement* element, const sead::SafeString& name, bool value,
                      sead::Heap* heap) {
    sead::FixedSafeString<64> text;
    text.format("%s", value ? "true" : "false");
    sead::XmlUtil::createBackChildAndSetupElement(element, name, text, heap);
}

sead::XmlDocument* XmlUtil::createTextDocument(void* data, u32 size, sead::Heap* heap) {
    sead::RamReadStream stream(data, size, sead::Stream::Modes::Binary);
    return sead::XmlDocument::create(&stream, heap, false, 0x4000);
}

sead::SafeString XmlUtil::getElementContentString(sead::XmlElement* element,
                                                  const sead::SafeString& path) {
    sead::XmlElement* found = element->findElementByAbsolutePath_(path);
    if (found)
        return found->getContentString();
    return sead::SafeString::cEmptyString;
}

}  // namespace aal
