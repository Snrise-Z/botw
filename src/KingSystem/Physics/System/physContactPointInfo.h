#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <cstddef>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadNamable.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

struct ContactPoint;

class ContactPointInfoBase : public sead::INamable {
public:
    using Points = sead::Buffer<ContactPoint*>;

    ContactPointInfoBase(const sead::SafeString& name, int mode, int only_penetrating_contacts,
                         int skip_disabled_contacts)
        : sead::INamable(name), mContactPointMode(mode),
          mOnlyPenetratingContacts(only_penetrating_contacts),
          mSkipDisabledContacts(skip_disabled_contacts) {}
    virtual ~ContactPointInfoBase() = default;
    virtual void freePoints() = 0;

    u32 getOnlyPenetratingContacts() const { return mOnlyPenetratingContacts; }
    void setOnlyPenetratingContacts(u32 value) { mOnlyPenetratingContacts = value; }

    /// Whether a contact with the given separating distance may be recorded. When
    /// mOnlyPenetratingContacts is set, only penetrating contacts (distance <= 0) are accepted.
    bool isContactPointDistanceAcceptable(float distance) const {
        return getOnlyPenetratingContacts() == 0 || distance <= 0;
    }

    u32 getSkipDisabledContacts() const { return mSkipDisabledContacts; }
    void setSkipDisabledContacts(u32 value) { mSkipDisabledContacts = value; }

    bool isLayerSubscribed(ContactLayer layer) const {
        const auto type = getContactLayerType(layer);
        return mSubscribedLayers[int(type)].isOnBit(getContactLayerBaseRelativeValue(layer));
    }

    // TODO: rename
    bool isLayerInMask2(ContactLayer layer) const {
        const auto type = getContactLayerType(layer);
        return mLayerMask2[int(type)].isOnBit(getContactLayerBaseRelativeValue(layer));
    }

    /// Subscribe to the given layer and clear it from mask 2.
    void subscribeLayer(ContactLayer layer) {
        const u32 mask = makeContactLayerMask(layer);
        const auto type = getContactLayerType(layer);
        mSubscribedLayers[int(type)].set(mask);
        mLayerMask2[int(type)].reset(mask);
    }

    /// Subscribe to the given layer and add it to mask 2 (used by areas, which want immediate
    /// callbacks).
    void enableLayer(ContactLayer layer) {
        const u32 mask = makeContactLayerMask(layer);
        const auto type = getContactLayerType(layer);
        mSubscribedLayers[int(type)].set(mask);
        mLayerMask2[int(type)].set(mask);
    }

    /// Clear all subscribed contact layers.
    void clearLayers() {
        mSubscribedLayers[0].makeAllZero();
        mSubscribedLayers[1].makeAllZero();
    }

    /// Subscribe to every contact layer.
    void subscribeAllLayers() {
        mSubscribedLayers[0].makeAllOne();
        mSubscribedLayers[1].makeAllOne();
    }

    /// Unsubscribe from the given layer.
    void unsubscribeLayer(ContactLayer layer) {
        mSubscribedLayers[int(getContactLayerType(layer))].resetBit(
            getContactLayerBaseRelativeValue(layer));
    }

    /// Add every contact layer to mask 2 (used to request immediate callbacks for every layer).
    void enableAllLayersInMask2() {
        mLayerMask2[0].makeAllOne();
        mLayerMask2[1].makeAllOne();
    }

    void setLayerMasks(const LayerMaskBuilder& builder) {
        for (int i = 0; i < NumContactLayerTypes; ++i) {
            mSubscribedLayers[i] = builder.getMasks()[i].layers;
            mLayerMask2[i] = builder.getMasks()[i].layers2;
        }
    }

public:
    // For internal use by the physics system.

    sead::Atomic<int>& getNumContactPoints() { return mNumContactPoints; }

    bool isLinked() const { return mListNode.isLinked(); }

    static constexpr size_t getListNodeOffset() {
        return offsetof(ContactPointInfoBase, mListNode);
    }

protected:
    friend class ContactMgr;

    sead::Atomic<int> mNumContactPoints;
    sead::SafeArray<sead::BitFlag32, 2> mSubscribedLayers;
    // TODO: rename
    sead::SafeArray<sead::BitFlag32, 2> mLayerMask2;
    /// Contact point registration mode. Values of 2 or more allow points to be registered even
    /// after the point buffer is full.
    u32 mContactPointMode{};
    /// When non-zero, only penetrating contacts (separating distance <= 0) are recorded.
    u32 mOnlyPenetratingContacts{};
    /// When non-zero, contacts that have been disabled by a callback are not recorded.
    u32 mSkipDisabledContacts{};
    sead::ListNode mListNode{};
};

class ContactPointInfo : public ContactPointInfoBase {
public:
    enum class ShouldDisableContact : bool {
        Yes = true,
        No = false,
    };

    /// Contact data passed to ContactCallback. The vector and collision-mask pointers are borrowed
    /// for the duration of the callback; copy their values if they are needed afterwards.
    struct Event {
        /// The other rigid body in the contact, rather than the body receiving the callback.
        RigidBody* body;
        const sead::Vector3f* position;
        const sead::Vector3f* separating_normal;
        const RigidBody::CollisionMasks* collision_masks;
    };

    class Iterator {
    public:
        enum class IsEnd : bool { Yes = true };

        enum class Point {
            BodyA,
            BodyB,
            Midpoint,
        };

        Iterator(const Points& points, int count);
        Iterator(const Points& points, int count, IsEnd is_end);

        Iterator& operator++() {
            ++mIdx;
            while (mIdx != mPointsNum && mPoints[mIdx]->flags.isOn(ContactPoint::Flag::Invalid))
                ++mIdx;
            return *this;
        }

        virtual void getPointPosition(sead::Vector3f* out, Point point) const;
        virtual sead::Vector3f getPointPosition(Point point) const;

        const ContactPoint* getPoint() const { return mPoints[mIdx]; }
        const ContactPoint* operator*() const { return getPoint(); }

        friend bool operator==(const Iterator& lhs, const Iterator& rhs) {
            return lhs.mIdx == rhs.mIdx;
        }
        friend bool operator!=(const Iterator& lhs, const Iterator& rhs) {
            return !operator==(lhs, rhs);
        }

    private:
        int mIdx = 0;
        const ContactPoint* const* mPoints = nullptr;
        int mPointsNum = 0;
        const ContactPoint* const* mPointsStart = nullptr;
    };

    /// The output parameter starts at ShouldDisableContact::No. Set it to Yes to request that the
    /// physical contact be disabled, independently of the return value.
    ///
    /// When called by ContactMgr::registerContactPoint, return false to skip recording the point,
    /// or true to allow recording (subject to available storage). ContactListener's manifold
    /// callback ignores the return value and only checks the ShouldDisableContact output.
    using ContactCallback = sead::IDelegate2R<ShouldDisableContact*, const Event&, bool>;

    static ContactPointInfo* make(sead::Heap* heap, int num, const sead::SafeString& name, int a,
                                  int b, int c);
    static void free(ContactPointInfo* instance);

    ContactPointInfo(const sead::SafeString& name, int a, int b, int c);
    ~ContactPointInfo() override;
    void freePoints() override;
    virtual void allocPoints(sead::Heap* heap, int num);

    ContactCallback* getContactCallback() const { return mContactCallback; }
    void setContactCallback(ContactCallback* cb) { mContactCallback = cb; }

    auto begin() const { return Iterator(mPoints, mNumContactPoints); }
    auto end() const { return Iterator(mPoints, mNumContactPoints, Iterator::IsEnd::Yes); }

protected:
    friend class ContactMgr;

    Points mPoints;
    ContactCallback* mContactCallback{};
};
KSYS_CHECK_SIZE_NX150(ContactPointInfo, 0x60);

}  // namespace ksys::phys
