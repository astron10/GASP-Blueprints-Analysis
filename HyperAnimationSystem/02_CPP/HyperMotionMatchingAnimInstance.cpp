// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#include "Animation/HyperMotionMatchingAnimInstance.h"

#include "Animation/AnimInstance.h"
#include "Animation/HyperMotionMatchingComponent.h"
#include "Animation/HyperMotionMatchingTypes.h"
#include "Animation/TrajectoryTypes.h"
#include "Components/HyperCharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"
#include "PoseSearch/MotionMatchingAnimNodeLibrary.h"
#include "PoseSearch/PoseSearchDatabase.h"
#include "PoseSearch/PoseSearchLibrary.h"
#include "PoseSearch/PoseSearchTrajectoryLibrary.h"

#include "Chooser.h"
#include "ChooserFunctionLibrary.h"
#include "IObjectChooser.h"

UHyperMotionMatchingAnimInstance::UHyperMotionMatchingAnimInstance()
{
}

void UHyperMotionMatchingAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	UpdateCachedReferences();
	bWasInAirLastUpdate = bIsInAir;
}

void UHyperMotionMatchingAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	UpdateCachedReferences();
}

void UHyperMotionMatchingAnimInstance::UpdateCachedReferences()
{
	if (!CharacterOwner)
	{
		CharacterOwner = Cast<ACharacter>(TryGetPawnOwner());
	}
	if (CharacterOwner)
	{
		if (!MovementComp)
		{
			MovementComp = CharacterOwner->FindComponentByClass<UHyperCharacterMovementComponent>();
		}
		MotionComp = CharacterOwner->FindComponentByClass<UHyperMotionMatchingComponent>();
	}
	bIsSandboxCharacterValid = CharacterOwner != nullptr && MovementComp != nullptr;
}

void UHyperMotionMatchingAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);

	LastDeltaSeconds = DeltaSeconds;
	if (!CharacterOwner || !MovementComp)
	{
		bIsSandboxCharacterValid = false;
		return;
	}

	bIsSandboxCharacterValid = true;

	Update_EssentialValues();
	Update_States();
	Update_Trajectory();
	Update_MovementDirection();
	Update_TargetRotation();
	Update_CVarDrivenVariables();
	Update_Logic();
}

void UHyperMotionMatchingAnimInstance::RefreshMMEssentialValues(float DeltaSeconds)
{
	CharacterTransform_LastFrame = CharacterTransform;
	CharacterTransform = CharacterOwner->GetActorTransform();

	// Reuse ACF's native offset-root result when the AnimGraph's OffsetRootBone node was evaluated.
	RootTransform = bOffsetRootBoneEnabled ? RootTrans : CharacterTransform;

	Acceleration_LastFrame = AccelerationVector;
	AccelerationVector = MovementComp->GetCurrentAcceleration();
	const float MaxAccel = FMath::Max(1.f, MovementComp->MaxAcceleration);
	AccelerationAmount = AccelerationVector.Size() / MaxAccel;
	HasAcceleration = AccelerationAmount > 0.f;

	Velocity_LastFrame = Velocity;
	Velocity = MovementComp->Velocity;
	Speed2D = Velocity.Size2D();
	HasVelocity = Speed2D > 5.f;
	VelocityAcceleration = (Velocity - Velocity_LastFrame) / FMath::Max(DeltaSeconds, 0.001f);
	if (HasVelocity)
	{
		LastNonZeroVelocity = Velocity;
	}

	const bool bInAirNow = MovementComp->IsFalling();
	bJustLanded = bWasInAirLastUpdate && !bInAirNow;
	if (bJustLanded)
	{
		LandVelocity = Velocity_LastFrame;
		if (MotionComp && MotionComp->HasJustLanded())
		{
			LandVelocity = MotionComp->LandVelocity;
		}
	}
	bWasInAirLastUpdate = bInAirNow;

	if (!IsMoving())
	{
		PreviousDesiredControllerYaw = ControlRotation.Yaw;
	}
}

void UHyperMotionMatchingAnimInstance::RefreshMMStates()
{
	Update_States();
}

void UHyperMotionMatchingAnimInstance::RefreshMMTrajectory(float DeltaSeconds)
{
	Update_Trajectory();
}

void UHyperMotionMatchingAnimInstance::Update_EssentialValues()
{
	RefreshMMEssentialValues(LastDeltaSeconds);
}

void UHyperMotionMatchingAnimInstance::Update_States()
{
	MovementMode_LastFrame = MovementMode;
	RotationMode_LastFrame = RotationMode;
	MovementState_LastFrame = MovementState;
	Gait_LastFrame = Gait;
	Stance_LastFrame = Stance;

	if (!CharacterOwner || !MovementComp)
	{
		return;
	}

	if (MovementComp->IsFalling())
	{
		MovementMode = EHyperMMMovementMode::InAir;
	}
	else if (MovementComp->IsMovingOnGround())
	{
		MovementMode = EHyperMMMovementMode::OnGround;
	}
	else
	{
		MovementMode = EHyperMMMovementMode::None;
	}

	RotationMode = MovementComp->IsCharacterStrafing() ? EHyperMMRotationMode::Strafe : EHyperMMRotationMode::OrientToMovement;

	MovementState = IsMoving() ? EHyperMMMovementState::Moving : EHyperMMMovementState::Idle;

	if (MotionComp)
	{
		Gait = MotionComp->GetGait();
	}
	else
	{
		switch (MovementComp->GetTargetLocomotionState())
		{
		case ELocomotionState::ESprint:
			Gait = EHyperMMGait::Sprint;
			break;
		case ELocomotionState::EWalk:
			Gait = EHyperMMGait::Walk;
			break;
		case ELocomotionState::EJog:
		default:
			Gait = EHyperMMGait::Run;
			break;
		}
	}

	Stance = CharacterOwner->bIsCrouched ? EHyperMMStance::Crouch : EHyperMMStance::Stand;
}

void UHyperMotionMatchingAnimInstance::Update_Trajectory()
{
	if (!CharacterOwner)
	{
		return;
	}

	const FPoseSearchTrajectoryData& TrajectoryData = Speed2D > 0.f ? TrajectoryGenerationData_Moving : TrajectoryGenerationData_Idle;
	FTransformTrajectory OutTrajectory;
	UPoseSearchTrajectoryLibrary::PoseSearchGenerateTransformTrajectory(
		this, TrajectoryData, LastDeltaSeconds, Trajectory, PreviousDesiredControllerYaw, OutTrajectory, -1.f, 30, 0.1f, 15);

	const TArray<AActor*> IgnoredActors;
	FTransformTrajectory CollidedTrajectory;
	UPoseSearchTrajectoryLibrary::HandleTransformTrajectoryWorldCollisions(
		CharacterOwner, this, OutTrajectory, true, 0.01f, CollidedTrajectory, TrajectoryCollision,
		TraceTypeQuery1, false, IgnoredActors, EDrawDebugTrace::None, true, 150.f);

	Trajectory = CollidedTrajectory;

	UPoseSearchTrajectoryLibrary::GetTransformTrajectoryVelocity(Trajectory, -0.3f, -0.2f, Trj_PastVelocity, false);
	UPoseSearchTrajectoryLibrary::GetTransformTrajectoryVelocity(Trajectory, 0.f, 0.2f, Trj_CurrentVelocity, false);
	UPoseSearchTrajectoryLibrary::GetTransformTrajectoryVelocity(Trajectory, 0.4f, 0.5f, Trj_FutureVelocity, false);
}

void UHyperMotionMatchingAnimInstance::Update_Logic()
{
	bJustTraversedCache = !IsSlotActive(FName(TEXT("DefaultSlot"))) && GetCurveValue(TraversalCurveName) > 0.f;
	if (MotionComp && MotionComp->IsDoingTraversalAction())
	{
		bJustTraversedCache = false;
	}
}

void UHyperMotionMatchingAnimInstance::Update_MotionMatching(const FAnimUpdateContext& Context, const FAnimNodeReference& Node)
{
	EAnimNodeReferenceConversionResult ConversionResult = EAnimNodeReferenceConversionResult::Failed;
	const FMotionMatchingAnimNodeReference MotionMatchingNode = UMotionMatchingAnimNodeLibrary::ConvertToMotionMatchingNode(Node, ConversionResult);
	if (ConversionResult == EAnimNodeReferenceConversionResult::Failed)
	{
		return;
	}

	TArray<UPoseSearchDatabase*> Databases;
	const UChooserTable* Chooser = bUseDenseDB ? DenseDatabaseChooser.Get() : SparseDatabaseChooser.Get();
	if (Chooser)
	{
		const TArray<UObject*> Objects = UChooserFunctionLibrary::EvaluateChooserMulti(this, Chooser, UPoseSearchDatabase::StaticClass());
		for (UObject* Object : Objects)
		{
			if (UPoseSearchDatabase* Database = Cast<UPoseSearchDatabase>(Object))
			{
				Databases.Add(Database);
			}
		}
	}
	else
	{
		for (const TObjectPtr<UPoseSearchDatabase>& Database : FallbackDatabases)
		{
			if (Database)
			{
				Databases.Add(Database.Get());
			}
		}
	}

#if !UE_BUILD_SHIPPING
	static int32 HyperMMUpdateCallbackLogCount = 0;
	if (HyperMMUpdateCallbackLogCount < 5)
	{
		++HyperMMUpdateCallbackLogCount;
		UE_LOG(LogTemp, Display, TEXT("HyperMM: Update_MotionMatching callback called, databases=%d"), Databases.Num());
	}
#endif

	if (Databases.Num() > 0)
	{
		UMotionMatchingAnimNodeLibrary::SetDatabasesToSearch(MotionMatchingNode, Databases, Get_MMInterruptMode());
	}
}

void UHyperMotionMatchingAnimInstance::Update_MotionMatching_PostSelection(const FAnimUpdateContext& Context, const FAnimNodeReference& Node)
{
	EAnimNodeReferenceConversionResult ConversionResult = EAnimNodeReferenceConversionResult::Failed;
	const FMotionMatchingAnimNodeReference MotionMatchingNode = UMotionMatchingAnimNodeLibrary::ConvertToMotionMatchingNode(Node, ConversionResult);
	if (ConversionResult == EAnimNodeReferenceConversionResult::Failed)
	{
		return;
	}

	FPoseSearchBlueprintResult SearchResult;
	bool bIsResultValid = false;
	UMotionMatchingAnimNodeLibrary::GetMotionMatchingSearchResult(MotionMatchingNode, SearchResult, bIsResultValid);
	CurrentSelectedDatabase = const_cast<UPoseSearchDatabase*>(SearchResult.SelectedDatabase.Get());
	CurrentDatabaseTags.Reset();
	if (CurrentSelectedDatabase)
	{
		UPoseSearchLibrary::GetDatabaseTags(CurrentSelectedDatabase, CurrentDatabaseTags);
	}

#if !UE_BUILD_SHIPPING
	static int32 HyperMMPostSelectionLogCount = 0;
	if (HyperMMPostSelectionLogCount < 5)
	{
		++HyperMMPostSelectionLogCount;
		UE_LOG(LogTemp, Display, TEXT("HyperMM: PostSelection callback called, valid=%s selected=%s"),
			bIsResultValid ? TEXT("true") : TEXT("false"),
			CurrentSelectedDatabase ? *CurrentSelectedDatabase->GetName() : TEXT("None"));
	}
#endif
}

bool UHyperMotionMatchingAnimInstance::IsMoving() const
{
	return MovementState == EHyperMMMovementState::Moving;
}

bool UHyperMotionMatchingAnimInstance::IsStarting() const
{
	return IsMoving() && Trj_FutureVelocity.Size2D() > Velocity.Size2D() + 100.f;
}

float UHyperMotionMatchingAnimInstance::Get_TrajectoryTurnAngle() const
{
	const FVector2D Current2D(Velocity.X, Velocity.Y);
	const FVector2D Future2D(Trj_FutureVelocity.X, Trj_FutureVelocity.Y);
	if (Current2D.IsNearlyZero() || Future2D.IsNearlyZero())
	{
		return 0.f;
	}
	const float Dot = FVector2D::DotProduct(Current2D, Future2D);
	const float Cross = FVector2D::CrossProduct(Current2D, Future2D);
	return FMath::RadiansToDegrees(FMath::Atan2(Cross, Dot));
}

bool UHyperMotionMatchingAnimInstance::IsPivoting() const
{
	if (!IsMoving() || Trj_FutureVelocity.IsNearlyZero())
	{
		return false;
	}
	const float Threshold = RotationMode == EHyperMMRotationMode::OrientToMovement ? 45.f : 30.f;
	return FMath::Abs(Get_TrajectoryTurnAngle()) >= Threshold;
}

float UHyperMotionMatchingAnimInstance::GetYawDifferenceFromRoot() const
{
	return FRotator::NormalizeAxis(CharacterTransform.Rotator().Yaw - RootTransform.Rotator().Yaw);
}

bool UHyperMotionMatchingAnimInstance::ShouldTurnInPlace() const
{
	const bool bStoppedTransition = MovementState == EHyperMMMovementState::Idle && MovementState_LastFrame == EHyperMMMovementState::Moving;
	return FMath::Abs(GetYawDifferenceFromRoot()) >= TurnInPlaceMaxAngle && (bStoppedTransition || RotationMode == EHyperMMRotationMode::Strafe);
}

bool UHyperMotionMatchingAnimInstance::ShouldSpinTransition() const
{
	return FMath::Abs(GetYawDifferenceFromRoot()) >= SpinTransitionAngle && Speed2D >= 150.f;
}

bool UHyperMotionMatchingAnimInstance::JustTraversed() const
{
	return bJustTraversedCache;
}

bool UHyperMotionMatchingAnimInstance::JustLanded_Light() const
{
	return bJustLanded && FMath::Abs(LandVelocity.Z) < FMath::Abs(HeavyLandSpeedThreshold);
}

bool UHyperMotionMatchingAnimInstance::JustLanded_Heavy() const
{
	return bJustLanded && FMath::Abs(LandVelocity.Z) >= FMath::Abs(HeavyLandSpeedThreshold);
}

bool UHyperMotionMatchingAnimInstance::PlayLand() const
{
	return MovementMode == EHyperMMMovementMode::OnGround && MovementMode_LastFrame == EHyperMMMovementMode::InAir;
}

bool UHyperMotionMatchingAnimInstance::PlayMovingLand() const
{
	return PlayLand() && FMath::Abs(Get_TrajectoryTurnAngle()) <= 120.f;
}

bool UHyperMotionMatchingAnimInstance::EnableSteering() const
{
	return IsMoving() || MovementMode == EHyperMMMovementMode::InAir;
}

FVector2D UHyperMotionMatchingAnimInstance::FromRotatorToAimOffset(const FRotator& InRot) const
{
	if (!CharacterOwner)
	{
		return FVector2D::ZeroVector;
	}
	const FRotator Delta = (InRot - CharacterOwner->GetActorRotation()).GetNormalized();
	return FVector2D(Delta.Yaw, Delta.Pitch);
}

FVector2D UHyperMotionMatchingAnimInstance::Get_AOValue() const
{
	if (!CharacterOwner)
	{
		return FVector2D::ZeroVector;
	}
	return FromRotatorToAimOffset(ControlRotation);
}

float UHyperMotionMatchingAnimInstance::Get_AO_Yaw() const
{
	return FMath::ClampAngle(Get_AOValue().X, -90.f, 90.f);
}

bool UHyperMotionMatchingAnimInstance::Enable_AO() const
{
	const FVector2D AO = Get_AOValue();
	const float Limit = MovementState == EHyperMMMovementState::Moving ? 180.f : 115.f;
	return FMath::Abs(AO.X) <= Limit && RotationMode == EHyperMMRotationMode::Strafe;
}

FVector UHyperMotionMatchingAnimInstance::CalculateRelativeAccelerationAmount() const
{
	if (!CharacterOwner)
	{
		return FVector::ZeroVector;
	}
	const FVector Relative = CharacterTransform.InverseTransformVectorNoScale(AccelerationVector);
	return Relative.GetClampedToMaxSize(1.f);
}

FVector2D UHyperMotionMatchingAnimInstance::Get_LeanAmount() const
{
	const FVector Relative = CalculateRelativeAccelerationAmount();
	const float Scale = FMath::GetMappedRangeValueClamped(FVector2D(200.f, 500.f), FVector2D(0.5f, 1.f), Speed2D);
	return FVector2D(Relative.X, Relative.Y) * Scale;
}

float UHyperMotionMatchingAnimInstance::Get_MMBlendTime() const
{
	if (MovementMode == EHyperMMMovementMode::InAir)
	{
		return Velocity.Z > 100.f ? 0.15f : 0.5f;
	}
	if (MovementMode == EHyperMMMovementMode::OnGround && MovementMode_LastFrame == EHyperMMMovementMode::InAir)
	{
		return 0.2f;
	}
	return 0.5f;
}

float UHyperMotionMatchingAnimInstance::Get_MMNotifyRecencyTimeOut() const
{
	return 0.2f;
}

EPoseSearchInterruptMode UHyperMotionMatchingAnimInstance::Get_MMInterruptMode() const
{
	const bool bModeChanged = MovementMode != MovementMode_LastFrame;
	const bool bStateChangedOnGround = MovementMode == EHyperMMMovementMode::OnGround && MovementState != MovementState_LastFrame;
	const bool bGaitChangedOnGround = MovementMode == EHyperMMMovementMode::OnGround && Gait != Gait_LastFrame;
	return (bModeChanged || bStateChangedOnGround || bGaitChangedOnGround) ? EPoseSearchInterruptMode::InterruptOnDatabaseChange : EPoseSearchInterruptMode::DoNotInterrupt;
}

FHyperMovementDirectionThresholds UHyperMotionMatchingAnimInstance::Get_MovementDirectionThresholds() const
{
	return MovementDirectionThresholds;
}

float UHyperMotionMatchingAnimInstance::Get_LandVelocity() const
{
	return FMath::Abs(LandVelocity.Z);
}

FFootPlacementPlantSettings UHyperMotionMatchingAnimInstance::Get_FootPlacementPlantSettings() const
{
	return PlantSettings_Default;
}

FFootPlacementInterpolationSettings UHyperMotionMatchingAnimInstance::Get_FootPlacementInterpolationSettings() const
{
	return InterpolationSettings_Default;
}

FRotator UHyperMotionMatchingAnimInstance::GetMountControlRot() const
{
	return ControlRotation;
}

float UHyperMotionMatchingAnimInstance::Get_StrafeYawRotationOffset() const
{
	// The sample reads this from a StrafeOffsetCurveContainer asset. That asset is not present in ProjectA;
	// return the neutral value and leave the property configurable in the lightweight AnimBP.
	return 0.f;
}

FQuat UHyperMotionMatchingAnimInstance::Get_DesiredFacing() const
{
	if (bUseExperimentalStateMachine)
	{
		const FQuat Desired(TargetRotation);
		const FQuat Offset(FVector::UpVector, FMath::DegreesToRadians(-90.f));
		return Desired * Offset;
	}

	FTransformTrajectorySample Sample;
	UPoseSearchTrajectoryLibrary::GetTransformTrajectorySampleAtTime(Trajectory, 0.5f, Sample, false);
	return UPoseSearchTrajectoryLibrary::GetTransformTrajectorySampleTransform(Sample).GetRotation();
}

void UHyperMotionMatchingAnimInstance::Update_MovementDirection()
{
	MovementDirectionLastFrame = MovementDirection;
	if (!IsMoving() || !CharacterOwner)
	{
		return;
	}

	const FVector DirectionVector = Trj_FutureVelocity.IsNearlyZero() ? Velocity : Trj_FutureVelocity;
	const float Angle = UKismetAnimationLibrary::CalculateDirection(DirectionVector, CharacterOwner->GetActorRotation());
	if (Angle >= -45.f && Angle < 45.f)
	{
		MovementDirection = EHyperDirection::Front;
	}
	else if (Angle >= 45.f && Angle < 135.f)
	{
		MovementDirection = EHyperDirection::Right;
	}
	else if (Angle >= -135.f && Angle < -45.f)
	{
		MovementDirection = EHyperDirection::Left;
	}
	else
	{
		MovementDirection = EHyperDirection::Back;
	}
}

void UHyperMotionMatchingAnimInstance::Update_TargetRotation()
{
	if (!CharacterOwner)
	{
		return;
	}

	const FRotator PreviousTarget = TargetRotation;
	if (RotationMode == EHyperMMRotationMode::Strafe)
	{
		TargetRotation = ControlRotation;
	}
	else
	{
		TargetRotation = CharacterOwner->GetActorRotation();
	}
	TargetRotationDelta = FRotator::NormalizeAxis(TargetRotation.Yaw - CharacterOwner->GetActorRotation().Yaw);
	if (!TargetRotation.Equals(PreviousTarget, 0.1f))
	{
		TargetRotationOnTransitionStart = PreviousTarget;
	}
}

void UHyperMotionMatchingAnimInstance::Update_CVarDrivenVariables()
{
	// The original sample also reads experimental state-machine and dense/sparse database CVars here.
	// ProjectA exposes these as editable UPROPERTY values instead of GASP CVars.
}
