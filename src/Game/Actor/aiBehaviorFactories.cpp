// Factory creation functions for behaviors. The make<T> instantiations are listed
// explicitly so that their symbols are emitted; the behavior factory table that
// references them will be added when all behavior classes have been decompiled.

#include "Game/Actor/AI/behaviorAcceptLSwordDamageDCCallback.h"
#include "Game/Actor/AI/behaviorActorFlagSetterAttensionNotice.h"
#include "Game/Actor/AI/behaviorAddRigidBodyToWorld.h"
#include "Game/Actor/AI/behaviorAirWallCollisionSpecify.h"
#include "Game/Actor/AI/behaviorAirWallMaterialSpecify.h"
#include "Game/Actor/AI/behaviorAnimalAttack.h"
#include "Game/Actor/AI/behaviorAnimalCounterFlagOn.h"
#include "Game/Actor/AI/behaviorAnimalNeckRotate.h"
#include "Game/Actor/AI/behaviorAnimalUnitIgnoreStickXLimit.h"
#include "Game/Actor/AI/behaviorAssassinBossBgmControl.h"
#include "Game/Actor/AI/behaviorAssassinBossBgmOnDelete.h"
#include "Game/Actor/AI/behaviorAssassinBossBgmRegist.h"
#include "Game/Actor/AI/behaviorAssassinBossBgmStop.h"
#include "Game/Actor/AI/behaviorAwarenessDarkAreaIgnore.h"
#include "Game/Actor/AI/behaviorAwarenessScale.h"
#include "Game/Actor/AI/behaviorAwarenessScaleByASEvent.h"
#include "Game/Actor/AI/behaviorAwnHearingParamChange.h"
#include "Game/Actor/AI/behaviorBalloonBehavior.h"
#include "Game/Actor/AI/behaviorBattleTensionUp.h"
#include "Game/Actor/AI/behaviorBeastGanonBgmCtrl.h"
#include "Game/Actor/AI/behaviorBeastGanonBgmStop.h"
#include "Game/Actor/AI/behaviorBeastGanonLastBlowOffMes.h"
#include "Game/Actor/AI/behaviorBeastGanonWPPrincessShout.h"
#include "Game/Actor/AI/behaviorBossBgm.h"
#include "Game/Actor/AI/behaviorBossBgmDamaged.h"
#include "Game/Actor/AI/behaviorBreakIceBlockAtAttackHit.h"
#include "Game/Actor/AI/behaviorCameraIndoorFlag.h"
#include "Game/Actor/AI/behaviorCameraNotify2Sound.h"
#include "Game/Actor/AI/behaviorCameraTalkFlag.h"
#include "Game/Actor/AI/behaviorCanRideAnimalTerror.h"
#include "Game/Actor/AI/behaviorCancelMessageSendToParts.h"
#include "Game/Actor/AI/behaviorCastleBarrierCollisionSpecify.h"
#include "Game/Actor/AI/behaviorChangeCharacterStandingOnFlag.h"
#include "Game/Actor/AI/behaviorChangeEnableNearTrigger.h"
#include "Game/Actor/AI/behaviorChangeEnemyNoticeUIState.h"
#include "Game/Actor/AI/behaviorCharacterControllerFormChange.h"
#include "Game/Actor/AI/behaviorClearFadeInCreate.h"
#include "Game/Actor/AI/behaviorCloseEye.h"
#include "Game/Actor/AI/behaviorConditionReset.h"
#include "Game/Actor/AI/behaviorCreateBgm.h"
#include "Game/Actor/AI/behaviorCreateEasel.h"
#include "Game/Actor/AI/behaviorCurseGanonBGMApplyLPF.h"
#include "Game/Actor/AI/behaviorCutGrass.h"
#include "Game/Actor/AI/behaviorDeleteConnectedCalcChild.h"
#include "Game/Actor/AI/behaviorDieEye.h"
#include "Game/Actor/AI/behaviorDisableBoneController.h"
#include "Game/Actor/AI/behaviorDisableCloth.h"
#include "Game/Actor/AI/behaviorDisableContactLayer.h"
#include "Game/Actor/AI/behaviorDisableForbidJob.h"
#include "Game/Actor/AI/behaviorDisableGiantArmorWeakPoint.h"
#include "Game/Actor/AI/behaviorDisableSkipCalcCloth.h"
#include "Game/Actor/AI/behaviorDisableWeakPointActor.h"
#include "Game/Actor/AI/behaviorElevatorBaseEmitPassingSe.h"
#include "Game/Actor/AI/behaviorEmitCreateDeleteEffect.h"
#include "Game/Actor/AI/behaviorEmitGanonHalfLifeDamageSe.h"
#include "Game/Actor/AI/behaviorEmitHalfLifeDamageSe.h"
#include "Game/Actor/AI/behaviorEmitInterest.h"
#include "Game/Actor/AI/behaviorEnemyFrontNeckRotate.h"
#include "Game/Actor/AI/behaviorEnemyGanonBgmStop.h"
#include "Game/Actor/AI/behaviorEnemyKeepAnimeDriven.h"
#include "Game/Actor/AI/behaviorEnemyNeckRotate.h"
#include "Game/Actor/AI/behaviorEnemyNeckRotateToOffsetAng.h"
#include "Game/Actor/AI/behaviorEnemyNoticeMasqueradeFlagSetter.h"
#include "Game/Actor/AI/behaviorEyeBlink.h"
#include "Game/Actor/AI/behaviorFadeLeaf.h"
#include "Game/Actor/AI/behaviorFootstepChanger.h"
#include "Game/Actor/AI/behaviorFootstepReactionChanger.h"
#include "Game/Actor/AI/behaviorFootstepSilencer.h"
#include "Game/Actor/AI/behaviorForceConfront.h"
#include "Game/Actor/AI/behaviorForceDispLifeGage.h"
#include "Game/Actor/AI/behaviorForceFallCliffEdgeChanger.h"
#include "Game/Actor/AI/behaviorForceFixed.h"
#include "Game/Actor/AI/behaviorForceSealSilentKill.h"
#include "Game/Actor/AI/behaviorGanonBeastFirstMessage.h"
#include "Game/Actor/AI/behaviorGelDisableEyeControl.h"
#include "Game/Actor/AI/behaviorGiantDownReaction.h"
#include "Game/Actor/AI/behaviorGiantEyeBlink.h"
#include "Game/Actor/AI/behaviorGiantGuardWeakPoint.h"
#include "Game/Actor/AI/behaviorGiantWeaponGrabAS.h"
#include "Game/Actor/AI/behaviorGreatGoddesStatueLightEffect.h"
#include "Game/Actor/AI/behaviorGuardFrontBarrier.h"
#include "Game/Actor/AI/behaviorGuardTgtControl.h"
#include "Game/Actor/AI/behaviorGuardToTargetBarrier.h"
#include "Game/Actor/AI/behaviorHideLifeGage.h"
#include "Game/Actor/AI/behaviorHitIceBlockBreak.h"
#include "Game/Actor/AI/behaviorHorseAttackBehavior.h"
#include "Game/Actor/AI/behaviorHorseNoise.h"
#include "Game/Actor/AI/behaviorHorseSetCollarBehavior.h"
#include "Game/Actor/AI/behaviorHorseSlipBehavior.h"
#include "Game/Actor/AI/behaviorHorseSwitchAttRideBehavior.h"
#include "Game/Actor/AI/behaviorHorseTerrorBehavior.h"
#include "Game/Actor/AI/behaviorIgnoreGiantArmorCondition.h"
#include "Game/Actor/AI/behaviorInWaterNoise.h"
#include "Game/Actor/AI/behaviorInterestNeckControl.h"
#include "Game/Actor/AI/behaviorInvalidateCondition.h"
#include "Game/Actor/AI/behaviorInvincible.h"
#include "Game/Actor/AI/behaviorLookAtOwnedHorse.h"
#include "Game/Actor/AI/behaviorLowCeilingController.h"
#include "Game/Actor/AI/behaviorLynelBodyFitToGroundNormal.h"
#include "Game/Actor/AI/behaviorLynelGearAttackCollision.h"
#include "Game/Actor/AI/behaviorLynelStandBody.h"
#include "Game/Actor/AI/behaviorNPCTerrorNeckControl.h"
#include "Game/Actor/AI/behaviorNavMeshNonAvoidPlayer.h"
#include "Game/Actor/AI/behaviorNeckBattleMode.h"
#include "Game/Actor/AI/behaviorNeckParamChange.h"
#include "Game/Actor/AI/behaviorNeckRotateToPlayer.h"
#include "Game/Actor/AI/behaviorNeckRotateToPlayerAndNPC.h"
#include "Game/Actor/AI/behaviorNoSensorBombLandNoise.h"
#include "Game/Actor/AI/behaviorNoSensorHoldNoise.h"
#include "Game/Actor/AI/behaviorNoSensorWaterInNoise.h"
#include "Game/Actor/AI/behaviorNpcClerkCheck.h"
#include "Game/Actor/AI/behaviorOctarockConstraint.h"
#include "Game/Actor/AI/behaviorOctarockHideForm.h"
#include "Game/Actor/AI/behaviorOctarockHideHPGage.h"
#include "Game/Actor/AI/behaviorOffOcculutionCulling.h"
#include "Game/Actor/AI/behaviorOffSmallRagdollReaction.h"
#include "Game/Actor/AI/behaviorOnAnimalSupportNrmCalcFrontRay.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreateAtTarget.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreateForLocator.h"
#include "Game/Actor/AI/behaviorOnChangeXLinkCreateTrgDrop.h"
#include "Game/Actor/AI/behaviorOnLeaveResetAttackInterval.h"
#include "Game/Actor/AI/behaviorOnStateXLinkCreate.h"
#include "Game/Actor/AI/behaviorOnTrgGuardOffTargetXLinkCreate.h"
#include "Game/Actor/AI/behaviorPartsMagneFollowRatioChanger.h"
#include "Game/Actor/AI/behaviorPlayASWithBurnState.h"
#include "Game/Actor/AI/behaviorPlayerEmitInterest.h"
#include "Game/Actor/AI/behaviorPlayerHoldNoise.h"
#include "Game/Actor/AI/behaviorPlayerLandNoise.h"
#include "Game/Actor/AI/behaviorPlayerMoveNoise.h"
#include "Game/Actor/AI/behaviorPlayerParasailAltitude.h"
#include "Game/Actor/AI/behaviorPlayerSlipXLinkEventBehavior.h"
#include "Game/Actor/AI/behaviorPlayerTriggerNoise.h"
#include "Game/Actor/AI/behaviorPosControl.h"
#include "Game/Actor/AI/behaviorPriestBossUrbosasFuryEShock.h"
#include "Game/Actor/AI/behaviorRagdollSmallDamageIdxChanger.h"
#include "Game/Actor/AI/behaviorReduceUpwardVelocity.h"
#include "Game/Actor/AI/behaviorRemoveNavMeshObj.h"
#include "Game/Actor/AI/behaviorRequestEventResident.h"
#include "Game/Actor/AI/behaviorRumbleController.h"
#include "Game/Actor/AI/behaviorSandwormBgmControl.h"
#include "Game/Actor/AI/behaviorSandwormTeraPach.h"
#include "Game/Actor/AI/behaviorSandwormTeraShapeChanger.h"
#include "Game/Actor/AI/behaviorSandwormTeraUpdateTypeSetter.h"
#include "Game/Actor/AI/behaviorSealNoPlayerNotice.h"
#include "Game/Actor/AI/behaviorSealNoticePlayerSound.h"
#include "Game/Actor/AI/behaviorSendControlFireMessage.h"
#include "Game/Actor/AI/behaviorSetAcceptOnlyBombDCCallback.h"
#include "Game/Actor/AI/behaviorSetAllNoDamageDCCallback.h"
#include "Game/Actor/AI/behaviorSetAllOneDamageDCCallback.h"
#include "Game/Actor/AI/behaviorSetAnimalSupportNormalCalc.h"
#include "Game/Actor/AI/behaviorSetAttension.h"
#include "Game/Actor/AI/behaviorSetAttensionASEvent.h"
#include "Game/Actor/AI/behaviorSetBasicThrownEnemyDCCallback.h"
#include "Game/Actor/AI/behaviorSetBattleNodeBasisSelfPosBattle.h"
#include "Game/Actor/AI/behaviorSetBoneControlNoSlow.h"
#include "Game/Actor/AI/behaviorSetChemicalOffensive.h"
#include "Game/Actor/AI/behaviorSetCollisionImpulseScale.h"
#include "Game/Actor/AI/behaviorSetDefenselessDCCallback.h"
#include "Game/Actor/AI/behaviorSetDefenselessInAirDCCallback.h"
#include "Game/Actor/AI/behaviorSetEnableResetToInitialState.h"
#include "Game/Actor/AI/behaviorSetEnemyChemicalPower.h"
#include "Game/Actor/AI/behaviorSetFixedNoActionDCCallBack.h"
#include "Game/Actor/AI/behaviorSetForceSmallRagdoll.h"
#include "Game/Actor/AI/behaviorSetGuardJustDamageCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreDrownDCCallBack.h"
#include "Game/Actor/AI/behaviorSetIgnoreGustDCCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreHorseDamage.h"
#include "Game/Actor/AI/behaviorSetIgnoreMultiDamageDCCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreReboundDCCallback.h"
#include "Game/Actor/AI/behaviorSetIgnoreSmallHitDCCallBack.h"
#include "Game/Actor/AI/behaviorSetInfRotSpeedToSpineController.h"
#include "Game/Actor/AI/behaviorSetIsAffectWeak.h"
#include "Game/Actor/AI/behaviorSetIsCalcSkipProhibited.h"
#include "Game/Actor/AI/behaviorSetJustAvoidHit1DamageDCCB.h"
#include "Game/Actor/AI/behaviorSetLocalBoneOffset.h"
#include "Game/Actor/AI/behaviorSetLocalBoneOffsetRandom.h"
#include "Game/Actor/AI/behaviorSetMotionType.h"
#include "Game/Actor/AI/behaviorSetNoReactionDCCallBack.h"
#include "Game/Actor/AI/behaviorSetNoWeakHitReactionDCCallBack.h"
#include "Game/Actor/AI/behaviorSetPlayerLargeAttackDeathDCCB.h"
#include "Game/Actor/AI/behaviorSetPopPoolDamageAttrDCCallback.h"
#include "Game/Actor/AI/behaviorSetRagdollBodyForceKeyframed.h"
#include "Game/Actor/AI/behaviorSetReceivedImpulseRate.h"
#include "Game/Actor/AI/behaviorSetStaticSystemGroupHandler.h"
#include "Game/Actor/AI/behaviorSetThroughArrow.h"
#include "Game/Actor/AI/behaviorSetThroughCloseWeapon.h"
#include "Game/Actor/AI/behaviorSetTransBoneForAnimeDriven.h"
#include "Game/Actor/AI/behaviorSetWindForceScale.h"
#include "Game/Actor/AI/behaviorSetXLinkProperty.h"
#include "Game/Actor/AI/behaviorShortRangeBattleAlignment.h"
#include "Game/Actor/AI/behaviorShowMessage3D.h"
#include "Game/Actor/AI/behaviorShowRandomMessage3D.h"
#include "Game/Actor/AI/behaviorSignalControl.h"
#include "Game/Actor/AI/behaviorSimpleAtvUnitDlgStop.h"
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpDlgRestWpTimeR3.h"
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgRnd3.h"
#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenSimpleDialog.h"
#include "Game/Actor/AI/behaviorSiteBossSetFlinchFlag.h"
#include "Game/Actor/AI/behaviorSoundStateLoad.h"
#include "Game/Actor/AI/behaviorSpeedEmitInterest.h"
#include "Game/Actor/AI/behaviorSpeedTerror.h"
#include "Game/Actor/AI/behaviorStopUpdateAwarenessBasePos.h"
#include "Game/Actor/AI/behaviorSubAS.h"
#include "Game/Actor/AI/behaviorSwarmPatternBeeAttack.h"
#include "Game/Actor/AI/behaviorSwarmPatternCross.h"
#include "Game/Actor/AI/behaviorSwarmPatternDisc.h"
#include "Game/Actor/AI/behaviorSwarmPatternDoubleRing.h"
#include "Game/Actor/AI/behaviorSwarmPatternHoldHomePos.h"
#include "Game/Actor/AI/behaviorSwarmPatternMovingSphere.h"
#include "Game/Actor/AI/behaviorSyncASFrameToAnimalUnit.h"
#include "Game/Actor/AI/behaviorSyncBodyASAndAnimalUnitAS.h"
#include "Game/Actor/AI/behaviorTargetFindSpreadToTag.h"
#include "Game/Actor/AI/behaviorTerrorBehavior.h"
#include "Game/Actor/AI/behaviorTriggerNoise.h"
#include "Game/Actor/AI/behaviorUnderSelectedReactionNoAction.h"
#include "Game/Actor/AI/behaviorViewLastAttackerPos.h"
#include "Game/Actor/AI/behaviorWeaponChemicalReset.h"
#include "Game/Actor/AI/behaviorXLinkCreateForSandworm.h"
#include "Game/Actor/AI/behaviorXLinkCreateModelTracks.h"
#include "Game/Actor/AI/behaviorXLinkCreateToParts.h"
#include "Game/Actor/AI/behaviorYunBoIconInfo.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/behaviorShowConstStringBoard.h"
#include "KingSystem/Sound/sndBgmCtrlBehavior.h"

namespace ksys::act::ai {

template Behavior*
BehaviorFactory::make<uking::behavior::SetEnableResetToInitialState>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetWindForceScale>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAnimalSupportNormalCalc>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreReboundDCCallback>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AnimalCounterFlagOn>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::XLinkCreateModelTracks>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LynelGearAttackCollision>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::XLinkCreateToParts>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::DieEye>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAllOneDamageDCCallback>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BossBgmDamaged>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerSlipXLinkEventBehavior>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyFrontNeckRotate>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GuardTgtControl>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RagdollSmallDamageIdxChanger>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerHoldNoise>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetThroughArrow>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ChangeEnemyNoticeUIState>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetBasicThrownEnemyDCCallback>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::EyeBlink>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreDrownDCCallBack>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceConfront>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerTriggerNoise>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreMultiDamageDCCallback>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternDisc>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayASWithBurnState>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableGiantArmorWeakPoint>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetForceSmallRagdoll>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OffSmallRagdollReaction>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternMovingSphere>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetJustAvoidHit1DamageDCCB>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::BossBgm>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetLocalBoneOffsetRandom>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::InvalidateCondition>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SyncASFrameToAnimalUnit>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HideLifeGage>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAttension>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::FootstepSilencer>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitCreateDeleteEffect>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::FadeLeaf>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OctarockHideForm>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorHoldNoise>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SandwormTeraShapeChanger>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CameraTalkFlag>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AcceptLSwordDamageDCCallback>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnTrgGuardOffTargetXLinkCreate>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetGuardJustDamageCallback>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceSealSilentKill>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RumbleController>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CharacterControllerFormChange>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternCross>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::WeaponChemicalReset>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RemoveNavMeshObj>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitInterest>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorWaterInNoise>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::YunBoIconInfo>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetDefenselessDCCallback>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PartsMagneFollowRatioChanger>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreateForLocator>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::CutGrass>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetThroughCloseWeapon>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::PosControl>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAttensionASEvent>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::TriggerNoise>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableForbidJob>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetCollisionImpulseScale>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetMotionType>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ViewLastAttackerPos>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetTransBoneForAnimeDriven>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerMoveNoise>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NoSensorBombLandNoise>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ChangeEnableNearTrigger>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AssassinBossBgmControl>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseSwitchAttRideBehavior>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ActorFlagSetterAttensionNotice>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ReduceUpwardVelocity>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreateAtTarget>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAcceptOnlyBombDCCallback>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetPopPoolDamageAttrDCCallback>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternDoubleRing>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BattleTensionUp>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::SetInfRotSpeedToSpineController>(
    const Behavior::InitArg& arg, sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerParasailAltitude>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetStaticSystemGroupHandler>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AirWallMaterialSpecify>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIsAffectWeak>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AwarenessScale>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OctarockConstraint>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitGanonHalfLifeDamageSe>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);

template Behavior*
BehaviorFactory::make<uking::behavior::ShowRandomMessage3D>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableBoneController>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::StopUpdateAwarenessBasePos>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerEmitInterest>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SyncBodyASAndAnimalUnitAS>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SendControlFireMessage>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::ForceFixed>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::FootstepReactionChanger>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SimpleAtvUnitOpenSimpleDialog>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ShowMessage3D>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnStateXLinkCreate>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BeastGanonBgmCtrl>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PriestBossUrbosasFuryEShock>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LynelBodyFitToGroundNormal>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::CloseEye>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetLocalBoneOffset>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetRagdollBodyForceKeyframed>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::Invincible>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GuardToTargetBarrier>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AwarenessScaleByASEvent>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GuardFrontBarrier>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::HorseNoise>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SiteBossSetFlinchFlag>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AnimalNeckRotate>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::InterestNeckControl>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::SpeedTerror>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetAllNoDamageDCCallback>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CastleBarrierCollisionSpecify>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnLeaveResetAttackInterval>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::CreateEasel>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseSlipBehavior>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CanRideAnimalTerror>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OctarockHideHPGage>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableWeakPointActor>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyNeckRotate>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreSmallHitDCCallBack>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::InWaterNoise>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NeckParamChange>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceDispLifeGage>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableSkipCalcCloth>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SimpleAtvUnitOpenDlgRnd3>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::XLinkCreateForSandworm>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OffOcculutionCulling>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AssassinBossBgmOnDelete>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AddRigidBodyToWorld>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CameraIndoorFlag>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetPlayerLargeAttackDeathDCCB>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CameraNotify2Sound>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableCloth>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BeastGanonLastBlowOffMes>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternBeeAttack>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AnimalUnitIgnoreStickXLimit>(const Behavior::InitArg& arg,
                                                                    sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetReceivedImpulseRate>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetChemicalOffensive>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GiantGuardWeakPoint>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::CreateBgm>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SandwormBgmControl>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ElevatorBaseEmitPassingSe>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GiantWeaponGrabAS>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseTerrorBehavior>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BreakIceBlockAtAttackHit>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<ksys::act::ai::ShowConstStringBoard>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ChangeCharacterStandingOnFlag>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyKeepAnimeDriven>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DisableContactLayer>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::IgnoreGiantArmorCondition>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::TargetFindSpreadToTag>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnAnimalSupportNrmCalcFrontRay>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ConditionReset>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AssassinBossBgmRegist>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LookAtOwnedHorse>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SealNoPlayerNotice>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::SubAS>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreGustDCCallback>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ClearFadeInCreate>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NeckBattleMode>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetEnemyChemicalPower>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BeastGanonWPPrincessShout>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetXLinkProperty>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GanonBeastFirstMessage>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GreatGoddesStatueLightEffect>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::DeleteConnectedCalcChild>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreateTrgDrop>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AwarenessDarkAreaIgnore>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HitIceBlockBreak>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIgnoreHorseDamage>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SignalControl>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::TerrorBehavior>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CurseGanonBGMApplyLPF>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);

template Behavior*
BehaviorFactory::make<uking::behavior::FootstepChanger>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyGanonBgmStop>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BalloonBehavior>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NeckRotateToPlayerAndNPC>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NpcClerkCheck>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::PlayerLandNoise>(const Behavior::InitArg& arg,
                                                        sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AssassinBossBgmStop>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::OnChangeXLinkCreate>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SandwormTeraPach>(const Behavior::InitArg& arg,
                                                         sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::BeastGanonBgmStop>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GelDisableEyeControl>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::SetBattleNodeBasisSelfPosBattle>(
    const Behavior::InitArg& arg, sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SwarmPatternHoldHomePos>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseSetCollarBehavior>(const Behavior::InitArg& arg,
                                                               sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetBoneControlNoSlow>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GiantDownReaction>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LynelStandBody>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetDefenselessInAirDCCallback>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::LowCeilingController>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetIsCalcSkipProhibited>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SealNoticePlayerSound>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::HorseAttackBehavior>(const Behavior::InitArg& arg,
                                                            sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EmitHalfLifeDamageSe>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SandwormTeraUpdateTypeSetter>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SoundStateLoad>(const Behavior::InitArg& arg,
                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NavMeshNonAvoidPlayer>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SimpleAtvUnitDlgStop>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetNoReactionDCCallBack>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);
template Behavior* BehaviorFactory::make<ksys::snd::BgmCtrlBehavior>(const Behavior::InitArg& arg,
                                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AnimalAttack>(const Behavior::InitArg& arg,
                                                     sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::UnderSelectedReactionNoAction>(const Behavior::InitArg& arg,
                                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::CancelMessageSendToParts>(const Behavior::InitArg& arg,
                                                                 sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetFixedNoActionDCCallBack>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SetNoWeakHitReactionDCCallBack>(const Behavior::InitArg& arg,
                                                                       sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NPCTerrorNeckControl>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior* BehaviorFactory::make<uking::behavior::EnemyNoticeMasqueradeFlagSetter>(
    const Behavior::InitArg& arg, sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::EnemyNeckRotateToOffsetAng>(const Behavior::InitArg& arg,
                                                                   sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AwnHearingParamChange>(const Behavior::InitArg& arg,
                                                              sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::SpeedEmitInterest>(const Behavior::InitArg& arg,
                                                          sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::GiantEyeBlink>(const Behavior::InitArg& arg,
                                                      sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ForceFallCliffEdgeChanger>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::RequestEventResident>(const Behavior::InitArg& arg,
                                                             sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::NeckRotateToPlayer>(const Behavior::InitArg& arg,
                                                           sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::ShortRangeBattleAlignment>(const Behavior::InitArg& arg,
                                                                  sead::Heap* heap);
template Behavior*
BehaviorFactory::make<uking::behavior::AirWallCollisionSpecify>(const Behavior::InitArg& arg,
                                                                sead::Heap* heap);

}  // namespace ksys::act::ai
