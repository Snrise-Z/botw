#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics2012/Dynamics/Entity/hkpEntityListener.h>
#include <Havok/Physics2012/Dynamics/World/Listener/hkpWorldPostSimulationListener.h>

class hkpCharacterRigidBodyCinfo;
class hkpRigidBody;

class hkpCharacterRigidBody : public hkReferencedObject,
                              public hkpEntityListener,
                              public hkpWorldPostSimulationListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterRigidBody)

    static const int m_magicNumber = 0x008df4a7;
    static const int m_notMagicNumber = 0x00fa2bb3;

    explicit hkpCharacterRigidBody(const hkpCharacterRigidBodyCinfo& cinfo);
    ~hkpCharacterRigidBody() override;

    // TODO: fix the signatures once hkpCharacterRigidBody is decompiled.
    virtual hkpRigidBody* getRigidBody();
    virtual void getSupportInfo();
    virtual void getGround();
    virtual void checkSupport();

    void postSimulationCallback(hkpWorld* world) override;
    void inactiveEntityMovedCallback(hkpEntity* entity) override;

private:
    // TODO: name the remaining fields once hkpCharacterRigidBody is decompiled.
    hkUint8 _20[0x68];  // 0x20
};
