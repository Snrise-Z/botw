#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace ksys::act {

class BaseProcHandle;
class InstParamPack;

class WeaponBase : public Actor {
    SEAD_RTTI_OVERRIDE(WeaponBase, Actor)
public:
    explicit WeaponBase(const BaseProc::CreateArg& arg);
    ~WeaponBase() override;

    bool areExtraActorsReady() const;
    bool hasCanPullGiantObjectTag();

    void spawnExtraActor1();
    void spawnExtraActor2();

    static void requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                         f32 scale, sead::Heap* heap,
                                         ksys::act::BaseProcHandle* handle, s32 life,
                                         ksys::act::InstParamPack* params, s32 task_lane_id);

    // 148
    virtual Actor* getParentActor();
    // 149
    virtual bool hasParentActor_();
    // 150
    virtual bool hasParentActor();
    // 151
    virtual bool isParentEqualToById(BaseProc* proc);
    // 152
    virtual bool isParentEqual(const BaseProcLink& link);
    // 153
    virtual void m153();
    // 154
    virtual void m154();
    // 155
    virtual void m155();
    // 156
    virtual void m156();
    // 157
    virtual bool m157();
    // 158
    virtual void m158();
    // 159
    virtual const sead::SafeString& m159() const;
    // 160
    virtual const sead::SafeString& m160() const;
    // 161
    virtual bool m161() const;
    // 162
    virtual void m162();
    // 163
    virtual void m163();
    // 164
    virtual void m164();
    // 165
    virtual void m165();
    // 166
    virtual void m166();
    // 167
    virtual void m167();
    // 168
    virtual void m168();
    // 169
    virtual void m169();
    // 170
    virtual void m170();
    // 171
    virtual void m171();
    // 172
    virtual void m172();
    // 173
    virtual void m173();
    // 174
    virtual void m174();
    // 175
    virtual void m175();
    // 176
    virtual void m176();
    // 177
    virtual void m177();
    // 178
    virtual void m178();
    // 179
    virtual void m179();
    // 180
    virtual void m180();
    // 181
    virtual void m181();
    // 182
    virtual bool m182();
    // 183
    virtual bool m183();
    // 184
    virtual bool m184();
    // 185
    virtual bool m185();
    // 186
    virtual bool m186();
    // 187
    virtual bool m187();
    // 188
    virtual bool m188();
    // 189
    virtual bool m189();
    // 190
    virtual bool m190();
    // 191
    virtual bool m191();
    // 192
    virtual bool m192();
    // 193
    virtual bool m193();
    // 194
    virtual bool m194();
    // 195
    virtual bool m195();
    // 196
    virtual bool m196();
    // 197
    virtual bool m197();
    // 198
    virtual void m198();
    // 199
    virtual bool m199_drop();
    // 200
    virtual void m200();
    // 201
    virtual void m201();
    // 202
    virtual void m202(bool on);
    // 203
    virtual bool m203();
    // 204
    virtual bool m204();
    // 205
    virtual bool m205();
    // 206
    virtual void m206();
    // 207
    virtual void m207();
    // 208
    virtual void m208();
    // 209
    virtual void m209(sead::Vector3f& vec);
    // 210
    virtual bool m210();
    // 211
    virtual void m211();
    // 212
    virtual void m212();
    // 213
    virtual void m213();
    // 214
    virtual void m214();
    // 215
    virtual void m215();
    // 216
    virtual void m216();
    // 217
    virtual void m217();
    // 218
    virtual void m218();
    // 219
    virtual bool m219();
    // 220
    virtual void m220();
    // 221
    virtual phys::RigidBody* m221();
    // 222
    virtual void m222();
    // 223
    virtual void m223();
    // 224
    virtual void m224();
    // 225
    virtual bool m225();
    // 226
    virtual bool m226();
    // 227
    virtual void m227();
    // 228
    virtual void m228();
    // 229
    virtual void m229();
    // 230
    virtual void m230();
    // 231
    virtual void m231();
    // 232
    virtual void m232();
    // 233
    virtual void m233();
    // 234
    virtual void m234();
    // 235
    virtual void m235();
    // 236
    virtual void m236();
    // 237
    virtual void m237();
    // 238
    virtual void m238();
    // 239
    virtual bool m239();
    // 240
    virtual void m240();
    // 241
    virtual void m241();
    // 242
    virtual void m242();
    // 243
    virtual void m243();
    // 244
    virtual void m244();
    // 245
    virtual void m245();
    // 246
    virtual void m246();
    // 247
    virtual void m247();
    // 248
    virtual void m248();
    // 249
    virtual void m249(const sead::Matrix34f& mtx, Actor* actor);
    // 250
    virtual void m250();

protected:
    void onEnterDelete_() override;

    // Helpers that are not part of the public interface.
    void x_0();
    void setVelocity(sead::Vector3f& vec);
    void setAngularVelocity(sead::Vector3f& vec);
    bool drop_(const sead::Vector3f& pos, const sead::Vector3f& vel, bool param);

public:
    /* 0x840 */ sead::CriticalSection mCS;
    /* 0x880 */ BaseProcLink _880;
    /* 0x890 */ BaseProcLink _890;
    /* 0x8a0 */ sead::FixedSafeString<32> _8a0;
    /* 0x8d8 */ sead::FixedSafeString<32> _8d8;
    /* 0x910 */ sead::Vector3f _910{0, 0, 0};
    /* 0x91c */ s32 _91c = -1;
    /* 0x920 */ u8 _920 = 0xff;
    /* 0x921 */ bool _921 = false;
    /* 0x922 */ bool _922 = false;
    /* 0x923 */ bool _923 = false;
    /* 0x924 */ bool _924 = false;
    /* 0x925 */ bool _925 = false;
    /* 0x928 */ sead::Vector3f _928{0, 0, 0};
    /* 0x934 */ bool _934 = false;
    /* 0x935 */ bool _935 = false;
    /* 0x936 */ bool _936 = false;
    /* 0x938 */ BaseProcLink mParentLink;
    /* 0x948 */ BaseProcLink _948;
    /* 0x958 */ BaseProcLink _958;
    /* 0x968 */ sead::FixedSafeString<32> _968;
    /* 0x9a0 */ sead::FixedSafeString<32> _9a0;
    /* 0x9d8 */ u64 _9d8 = 0;
    /* 0x9e0 */ u64 _9e0 = 0;
    /* 0x9e8 */ u64 _9e8 = 0;
    /* 0x9f0 */ s32 _9f0 = -1;
    /* 0x9f4 */ sead::BitFlag8 _9f4;
    /* 0x9f8 */ s32 _9f8 = -1;
    /* 0xa00 */ ModelBindInfo mModelBindInfo;
    /* 0xaa0 */ BaseProcHandle mExtraActorHandle;
    /* 0xab0 */ u8 _ab0 = 0;
};
KSYS_CHECK_SIZE_NX150(WeaponBase, 0xab8);

}  // namespace ksys::act
