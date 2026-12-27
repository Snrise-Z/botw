#include "aal/GroupReader.h"

#include <prim/seadEndian.h>
#include <prim/seadPtrUtil.h>

namespace aal {

GroupReader::GroupReader(const void* data)
    : mData(nullptr), mGroupTree(nullptr), mGroupParamTable(nullptr), mStringTable(nullptr) {
    const auto* header = static_cast<const Header*>(data);
    const auto& tag = header->mMagic;
    const u32 magic = tag[0] | (tag[1] << 8) | (tag[2] << 16) | (tag[3] << 24);
    if (magic != ('A' | ('G' << 8) | ('S' << 16) | ('T' << 24)))
        return;
    if (sead::Endian::markToEndian(header->mBom) != sead::Endian::getHostEndian())
        return;
    if (header->mVersion != 2)
        return;

    mGroupTree =
        static_cast<const GroupTree*>(sead::PtrUtil::addOffset(data, header->mGroupTreeOffset));
    mGroupParamTable = static_cast<const GroupParamTable*>(
        sead::PtrUtil::addOffset(data, header->mGroupParamTableOffset));
    mStringTable =
        static_cast<const StringTable*>(sead::PtrUtil::addOffset(data, header->mStringTableOffset));
    mData = header;
}

const char* GroupReader::getDefaultGroupName() const {
    if (!isValid())
        return nullptr;
    return getString(mGroupTree->mDefaultGroupNameIndex);
}

const char* GroupReader::getString(s32 index) const {
    return mStringTable ? &mStringTable->mStrings[index] : nullptr;
}

const GroupReader::GroupTreeNode* GroupReader::getGroupTreeNode(const GroupTreeNode* node,
                                                                s32 index) const {
    if (!isValid())
        return nullptr;
    if (!node)
        return &mGroupTree->mRoot;
    if (index >= node->mNumChildren)
        return nullptr;

    const GroupTreeNode* child = node + 1;
    for (s32 i = 0; i < node->mNumChildren; ++i) {
        if (i == index)
            return child;
        const auto* next = reinterpret_cast<const u8*>(child) + child->mNextSiblingOffset;
        child = reinterpret_cast<const GroupTreeNode*>(next);
    }
    return nullptr;
}

const GroupReader::GroupParam* GroupReader::getGroupParam(s32 index) const {
    if (!isValid())
        return nullptr;
    if (index >= mGroupParamTable->mCount)
        return nullptr;
    return static_cast<const GroupParam*>(
        sead::PtrUtil::addOffset(mData, mGroupParamTable->mOffsets[index]));
}

}  // namespace aal
