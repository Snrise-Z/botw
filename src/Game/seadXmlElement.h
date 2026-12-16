#pragma once

#include <container/seadObjList.h>
#include <container/seadTreeNode.h>
#include <prim/seadSafeString.h>

namespace sead {

class Heap;
class XmlDocument;

/// Minimal definition of sead::XmlElement.
///
/// The full class is not part of the decompiled sead sources yet; only the parts used by
/// agl::utl and sead::XmlDocument are modelled here.
class XmlElement : public TreeNode {
public:
    /// Controls how the content of the element is serialized.
    enum class ElementType {
        String,
        CData,
        Binary,
    };

    /// A name/value pair attached to an element.
    struct XmlAttribute {
        HeapSafeStringBase<char> mName;   // 0x00
        HeapSafeStringBase<char> mValue;  // 0x18
    };
    static_assert(sizeof(XmlAttribute) == 0x30);

    XmlElement();
    virtual ~XmlElement();

    void setName(const SafeString& name) { mName.copy(name); }

    XmlElement* getChild() const { return static_cast<XmlElement*>(mChild); }
    XmlElement* getNext() const { return static_cast<XmlElement*>(mNext); }

    void addAttribute(const SafeString& name, const SafeString& value, Heap* heap);
    void updateAttribute(const SafeString& name, const SafeString& value, Heap* heap);
    void expandAttributeList(s32 count, Heap* heap);

    XmlElement* findElementByAbsolutePath_(const SafeString& path) const;
    SafeString findAttributeValue(const SafeString& name) const;

    SafeString getContentString() const;
    void setContentString(const SafeString& content, Heap* heap);

private:
    friend class XmlDocument;

    FixedSafeString<64> mName;             // 0x28
    const char* mContent;                  // 0x80
    u32 mContentSize;                      // 0x88
    bool mContentOwned;                    // 0x8c
    ElementType mType;                     // 0x90
    u8 _94[4];                             // 0x94
    ObjList<XmlAttribute> mAttributeList;  // 0x98
    u8 _c8[8];                             // 0xc8
};

}  // namespace sead
