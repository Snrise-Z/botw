#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {

class Heap;
class ReadStream;
class WriteStream;

/// Minimal definition of sead::XmlElement.
///
/// The full class is not part of the decompiled sead sources yet; only the members and
/// methods used by the decompiled code are modelled here.
class XmlElement {
public:
    /// Rename this element. The name is stored in the element's inline buffer.
    void setTagName(const SafeString& name) { mTagName.copy(name); }
    const FixedSafeString<64>& getTagName() const { return mTagName; }

    XmlElement* findElementByAbsolutePath_(const SafeString& path) const;
    SafeString getContentString() const;

private:
    u8 _00[0x28];
    FixedSafeString<64> mTagName;  // 0x28
};

/// Minimal definition of sead::XmlDocument.
///
/// The full class is not part of the decompiled sead sources yet; only its polymorphic
/// destructor is needed by the replay writer and its save() by agl::detail::FileIOMgr.
class XmlDocument {
public:
    virtual ~XmlDocument();

    static XmlDocument* create(ReadStream* stream, Heap* heap, bool flag, u32 flags);

    XmlElement* getRootElement() const { return mRootElement; }

    void save(WriteStream* stream, Heap* heap, bool flag, XmlElement* element) const;

private:
    XmlElement* mRootElement;  // 0x08
};

class XmlUtil {
public:
    static XmlElement* createBackSiblingElement(XmlElement* element, Heap* heap);

    static XmlElement* createBackChildElement(XmlElement* element, Heap* heap);

    static XmlElement* createBackChildAndSetupElement(XmlElement* element, const SafeString& name,
                                                      const SafeString& value, Heap* heap);
};

}  // namespace sead
