// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#include "Animation/HyperMotionMatchingComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/HyperMotionMatchingTypes.h"
#include "Components/CapsuleComponent.h"
#include "Components/HyperCharacterMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Curves/CurveFloat.h"
#include "DrawDebugHelpers.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HyperVaultComponent.h"
#include "Kismet/GameplayStatics.h"
#include "KismetAnimationLibrary.h"
#include "MotionWarpingComponent.h"
#include "Net/UnrealNetwork.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

#include "ChooserFunctionLibrary.h"
#include "IObjectChooser.h"

namespace
{
	const FName NFrontLedgeTarget(TEXT("FrontLedge"));
	const FName NBackLedgeTarget(TEXT("BackLedge"));
	const FName NBackFloorTarget(TEXT("BackFloor"));

	const FGameplayTag& GetJumpFoleyTag()
	{
		static const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(TEXT("Foley.Event.Jump")), false);
		return Tag;
	}

	const FGameplayTag& GetLandFoleyTag()
	{
		static const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(TEXT("Foley.Event.Land")), false);
		return Tag;
	}

	float CalculateDirectionFor(const FVector& Velocity, const FRotator& ActorRotation)
	{
		return UKismetAnimationLibrary::CalculateDirection(Velocity, ActorRotation);
	}
}

UHyperMotionMatchingComponent::UHyperMotionMatchingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickGroup = TG_DuringPhysics;
	PrimaryComponentTick.EndTickGroup = TG_PrePhysics;
	PrimaryComponentTick.bAllowTickOnDedicatedServer = true;
	bAutoActivate = false;
	SetIsReplicatedByDefault(true);
}

void UHyperMotionMatchingComponent::BeginPlay()
{
	Super::BeginPlay();

	UpdateReferences();

	if (CharOwner)
	{
		CharOwner->LandedDelegate.AddUniqueDynamic(this, &UHyperMotionMatchingComponent::HandleLanded);

		if (CharOwner->GetLocalRole() == ROLE_SimulatedProxy)
		{
			CharOwner->OnCharacterMovementUpdated.AddUniqueDynamic(this, &UHyperMotionMatchingComponent::HandleCharacterMovementUpdated);
		}
	}

#if !UE_BUILD_SHIPPING
	UE_LOG(LogTemp, Display, TEXT("HyperMM: Component BeginPlay owner=%s CMC=%s Mesh=%s"),
		*GetNameSafe(GetOwner()), *GetNameSafe(CharacterMovement), *GetNameSafe(Mesh));
#endif
}

void UHyperMotionMatchingComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TraversalEndTimerHandle);
	}

	if (CharOwner)
	{
		CharOwner->LandedDelegate.RemoveDynamic(this, &UHyperMotionMatchingComponent::HandleLanded);
		CharOwner->OnCharacterMovementUpdated.RemoveDynamic(this, &UHyperMotionMatchingComponent::HandleCharacterMovementUpdated);
	}

	if (UAnimInstance* AnimInstance = TraversalAnimInstance.Get())
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &UHyperMotionMatchingComponent::HandleMontageEnded);
	}

	Super::EndPlay(EndPlayReason);
}

void UHyperMotionMatchingComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UHyperMotionMatchingComponent, TraversalResult);
	DOREPLIFETIME(UHyperMotionMatchingComponent, CharacterInputState);
}

void UHyperMotionMatchingComponent::UpdateReferences()
{
	CharOwner = Cast<ACharacter>(GetOwner());
	if (!CharOwner)
	{
		CharacterMovement = nullptr;
		MotionWarping = nullptr;
		Mesh = nullptr;
		CapsuleComponent = nullptr;
		VaultComponent = nullptr;
		return;
	}

	CharacterMovement = CharOwner->FindComponentByClass<UHyperCharacterMovementComponent>();
	MotionWarping = CharOwner->FindComponentByClass<UMotionWarpingComponent>();
	VaultComponent = CharOwner->FindComponentByClass<UHyperVaultComponent>();
	Mesh = CharOwner->GetMesh();
	CapsuleComponent = CharOwner->GetCapsuleComponent();
}

void UHyperMotionMatchingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!CharOwner || !CharacterMovement)
	{
		return;
	}

	// Mirrors EventTick of the sample: read ACF state, compute the desired gait and optionally feed CMC.
	SyncACFData();
	UpdateMovement_PreCMC();

#if !UE_BUILD_SHIPPING
	static int32 HyperMMComponentTickLogCount = 0;
	if (HyperMMComponentTickLogCount < 3)
	{
		++HyperMMComponentTickLogCount;
		UE_LOG(LogTemp, Display, TEXT("HyperMM: Component Tick owner=%s gait=%d velocity=%s"),
			*GetNameSafe(GetOwner()), static_cast<int32>(Gait), *CharacterMovement->Velocity.ToString());
	}
#endif

	// The original sample calls TryTraversalAction every falling tick. Keep that for the locally
	// controlled pawn; remote simulated proxies must not send Server RPCs for traversals.
	if (!bDoingTraversalAction && CharacterMovement->IsFalling() && CharOwner->IsLocallyControlled())
	{
		bool bCheckFailed = true;
		bool bMontageFailed = false;
		const FHyperTraversalCheckInputs Inputs = GetTraversalCheckInputs();
		TryTraversalAction(Inputs, bCheckFailed, bMontageFailed);
	}
}

void UHyperMotionMatchingComponent::SetWantsWalk(bool bWantsToWalk)
{
	CharacterInputState.bWantsToWalk = bWantsToWalk;
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		UpdateInputState_Server(CharacterInputState);
	}
}

void UHyperMotionMatchingComponent::Sprint(bool bWantsToSprint)
{
	CharacterInputState.bWantsToSprint = bWantsToSprint;
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		UpdateInputState_Server(CharacterInputState);
	}
}

void UHyperMotionMatchingComponent::Aim(bool bWantsToAim)
{
	CharacterInputState.bWantsToAim = bWantsToAim;
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		UpdateInputState_Server(CharacterInputState);
	}
}

void UHyperMotionMatchingComponent::SetInput(const FVector2D& InInputVector)
{
	InputVector = InInputVector;
}

void UHyperMotionMatchingComponent::UpdateInputState_Server_Implementation(FHyperCharacterInputState NewInputState)
{
	CharacterInputState = NewInputState;
}

void UHyperMotionMatchingComponent::TriggerTraversal()
{
	if (bDoingTraversalAction)
	{
		return;
	}
	bool bCheckFailed = true;
	bool bMontageFailed = false;
	TryTraversalAction(GetTraversalCheckInputs(), bCheckFailed, bMontageFailed);
}

void UHyperMotionMatchingComponent::StartTraversal()
{
	if (bDoingTraversalAction)
	{
		return;
	}

	bool bCheckFailed = true;
	bool bMontageFailed = false;
	TryTraversalAction(GetTraversalCheckInputs(), bCheckFailed, bMontageFailed);

	if (bCheckFailed || bMontageFailed)
	{
		if (CharOwner)
		{
			CharOwner->Jump();
		}
	}
}

bool UHyperMotionMatchingComponent::HasFullMovementInput() const
{
	if (!CharOwner)
	{
		return false;
	}

	if (MovementStickMode == EHyperMMAnalogStickBehavior::FixedWalkRun || MovementStickMode == EHyperMMAnalogStickBehavior::VariableWalkRun)
	{
		return CharOwner->GetPendingMovementInputVector().Size2D() >= AnalogWalkRunThreshold;
	}

	return true;
}

bool UHyperMotionMatchingComponent::HasMovementInputVector() const
{
	return CharOwner && !CharOwner->GetPendingMovementInputVector().IsNearlyZero();
}

bool UHyperMotionMatchingComponent::CanSprint() const
{
	// The sample's CanSprint returns the sprint intent from CharacterInputState.
	return CharacterInputState.bWantsToSprint;
}

FVector2D UHyperMotionMatchingComponent::GetMovementInputScaleValue(const FVector2D& Input) const
{
	// Same analog scaling contract as GASP 1.12: fixed modes normalize, variable modes preserve stick deflection.
	if (MovementStickMode == EHyperMMAnalogStickBehavior::VariableSingleGait || MovementStickMode == EHyperMMAnalogStickBehavior::VariableWalkRun)
	{
		return Input;
	}
	return Input.GetSafeNormal();
}

EHyperMMGait UHyperMotionMatchingComponent::GetDesiredGait() const
{
	if (!CharacterMovement)
	{
		return EHyperMMGait::Walk;
	}

	if (GetNetMode() == NM_Standalone)
	{
		const bool bFullInput = HasFullMovementInput();
		if (CanSprint())
		{
			return bFullInput ? EHyperMMGait::Sprint : EHyperMMGait::Run;
		}
		if (CharacterInputState.bWantsToWalk)
		{
			return EHyperMMGait::Walk;
		}
		return bFullInput ? EHyperMMGait::Run : EHyperMMGait::Walk;
	}

	switch (CharacterMovement->GetTargetLocomotionState())
	{
	case ELocomotionState::EWalk:
		return EHyperMMGait::Walk;
	case ELocomotionState::EJog:
		return EHyperMMGait::Run;
	case ELocomotionState::ESprint:
		return EHyperMMGait::Sprint;
	case ELocomotionState::EIdle:
	default:
		return EHyperMMGait::Walk;
	}
}

float UHyperMotionMatchingComponent::GetStrafeSpeedMap(bool bForCrouch) const
{
	if (!StrafeSpeedMapCurve || !CharOwner || !CharacterMovement)
	{
		return 0.f;
	}

	const bool bUseCurve = bForCrouch ? !CharacterMovement->bOrientRotationToMovement : CharacterMovement->bUseControllerDesiredRotation;
	if (!bUseCurve)
	{
		return 0.f;
	}

	const float Direction = CalculateDirectionFor(CharacterMovement->Velocity, CharOwner->GetActorRotation());
	return StrafeSpeedMapCurve->GetFloatValue(FMath::Abs(Direction));
}

FVector UHyperMotionMatchingComponent::InterpolateSpeedForDirection(const FVector& SpeedRange, float StrafeSpeedMap) const
{
	StrafeSpeedMap = FMath::Clamp(StrafeSpeedMap, 0.f, 2.f);
	if (StrafeSpeedMap < 1.f)
	{
		return FVector(FMath::Lerp(SpeedRange.X, SpeedRange.Y, StrafeSpeedMap));
	}
	return FVector(FMath::Lerp(SpeedRange.Y, SpeedRange.Z, StrafeSpeedMap - 1.f));
}

float UHyperMotionMatchingComponent::CalculateMaxSpeed() const
{
	if (!CharacterMovement || !CharOwner)
	{
		return 0.f;
	}

	const FVector& Speeds = Gait == EHyperMMGait::Sprint
		? SprintSpeeds
		: (Gait == EHyperMMGait::Run ? RunSpeeds : WalkSpeeds);
	const FVector Interpolated = InterpolateSpeedForDirection(Speeds, GetStrafeSpeedMap(false));
	return Interpolated.X;
}

float UHyperMotionMatchingComponent::CalculateMaxCrouchSpeed() const
{
	const FVector Interpolated = InterpolateSpeedForDirection(CrouchSpeeds, GetStrafeSpeedMap(true));
	return Interpolated.X;
}

float UHyperMotionMatchingComponent::CalculateGroundFriction() const
{
	// The sample uses a constant 5 cm/s^2 style ground friction for both gait branches.
	return 5.f;
}

float UHyperMotionMatchingComponent::CalculateBrakingFriction() const
{
	if (!CharacterMovement)
	{
		return 0.f;
	}
	return CharacterMovement->GetCurrentAcceleration().IsNearlyZero() ? 3.f : 0.f;
}

float UHyperMotionMatchingComponent::CalculateBrakingDeceleration() const
{
	return HasMovementInputVector() ? 500.f : 2000.f;
}

float UHyperMotionMatchingComponent::CalculateMaxAcceleration() const
{
	return 800.f;
}

void UHyperMotionMatchingComponent::ApplyMovementToCMC()
{
	if (!CharacterMovement)
	{
		return;
	}

	CharacterMovement->MaxAcceleration = CalculateMaxAcceleration();
	CharacterMovement->BrakingDecelerationWalking = CalculateBrakingDeceleration();
	CharacterMovement->GroundFriction = CalculateGroundFriction();
	CharacterMovement->MaxWalkSpeed = CalculateMaxSpeed();
	CharacterMovement->MaxWalkSpeedCrouched = CalculateMaxCrouchSpeed();
}

void UHyperMotionMatchingComponent::UpdateMovement_PreCMC()
{
	if (!CharacterMovement)
	{
		return;
	}

	Gait = GetDesiredGait();
	if (bApplyCalculatedMovementToCMC)
	{
		ApplyMovementToCMC();
	}
}

void UHyperMotionMatchingComponent::UpdateRotation_PreCMC()
{
	if (!CharacterMovement || !CharOwner || !bApplyRotationSettingsToCMC)
	{
		return;
	}

	if (CharacterMovement->IsFalling())
	{
		CharacterMovement->RotationRate = FRotator(0.f, 200.f, 0.f);
	}
	else
	{
		CharacterMovement->RotationRate = FRotator(0.f, -1.f, 0.f);
	}
}

void UHyperMotionMatchingComponent::SyncACFData()
{
	if (!CharacterMovement)
	{
		return;
	}

	if (bUseOriginalSampleInputSync)
	{
		// Exact assignments from the sample Set node (SyncACFData graph).
		CharacterInputState.bWantsToSprint = CharacterMovement->IsSprinting();
		CharacterInputState.bWantsToWalk = CharacterMovement->GetTargetLocomotionState() == ELocomotionState::EWalk;
		CharacterInputState.bWantsToStrafe = true;
		CharacterInputState.bWantsToAim = true;
	}
	else
	{
		CharacterInputState.bWantsToSprint = CharacterInputState.bWantsToSprint && CharacterMovement->IsSprinting();
		CharacterInputState.bWantsToStrafe = CharacterMovement->IsCharacterStrafing();
		CharacterInputState.bWantsToAim = CharacterMovement->GetIsAiming();
	}

	Gait = GetDesiredGait();
}

float UHyperMotionMatchingComponent::CalculateObstacleHeight(const FVector& OwnerLocation, float CapsuleHalfHeight, const FVector& FrontEdgeLocation) const
{
	return FMath::Abs((OwnerLocation - FVector(0.f, 0.f, CapsuleHalfHeight) - FrontEdgeLocation).Z);
}

FHyperTraversalCheckInputs UHyperMotionMatchingComponent::GetTraversalCheckInputs() const
{
	FHyperTraversalCheckInputs Inputs;
	if (!CharOwner || !CharacterMovement)
	{
		return Inputs;
	}

	const FVector Forward = CharOwner->GetActorForwardVector();
	const EMovementMode Mode = CharacterMovement->MovementMode;

	if (Mode == MOVE_Falling)
	{
		// GASP 1.12's falling inputs; the sample uses the same forward vector and a shorter capsule.
		Inputs.TraceForwardDirection = Forward;
		Inputs.TraceForwardDistance = 75.f;
		Inputs.TraceOriginOffset = FVector::ZeroVector;
		Inputs.TraceEndOffset = FVector(0.f, 0.f, 50.f);
		Inputs.TraceRadius = 30.f;
		Inputs.TraceHalfHeight = 86.f;
		return Inputs;
	}

	if (Mode == MOVE_None || Mode == MOVE_Walking || Mode == MOVE_NavWalking)
	{
		const FVector LocalVelocity = CharOwner->GetActorRotation().UnrotateVector(CharacterMovement->Velocity);
		Inputs.TraceForwardDirection = Forward;
		Inputs.TraceForwardDistance = FMath::GetMappedRangeValueClamped(FVector2D(0.f, 500.f), FVector2D(75.f, 350.f), LocalVelocity.X);
		Inputs.TraceOriginOffset = FVector::ZeroVector;
		Inputs.TraceEndOffset = FVector::ZeroVector;
		Inputs.TraceRadius = 30.f;
		Inputs.TraceHalfHeight = 60.f;
	}

	return Inputs;
}

FCollisionQueryParams UHyperMotionMatchingComponent::GetQueryParams() const
{
	FCollisionQueryParams Params(SCENE_QUERY_STAT(HyperTraversal), true);
	if (CharOwner)
	{
		Params.AddIgnoredActor(CharOwner);
		TArray<AActor*> Children;
		CharOwner->GetAllChildActors(Children);
		Params.AddIgnoredActors(Children);
	}
	return Params;
}

bool UHyperMotionMatchingComponent::SweepTrace(UWorld* World, FHitResult& OutHit, const FVector& Start, const FVector& End, float Radius, float HalfHeight, ECollisionChannel Channel) const
{
	if (!World)
	{
		return false;
	}
	return World->SweepSingleByChannel(OutHit, Start, End, FQuat::Identity, Channel, FCollisionShape::MakeCapsule(Radius, HalfHeight), GetQueryParams());
}

bool UHyperMotionMatchingComponent::TraceAlongHitPlane(const FHitResult& Hit, const FVector& Direction, float TraceLength, FHitResult& OutHit) const
{
	if (!Hit.GetComponent() || !GetWorld())
	{
		return false;
	}
	return Hit.GetComponent()->LineTraceComponent(OutHit, Hit.ImpactPoint - Hit.ImpactNormal * TraceLength, Hit.ImpactPoint, GetQueryParams());
}

bool UHyperMotionMatchingComponent::ComputeLedgeData(FHitResult& Hit, FHyperTraversalCheckResult& OutResult) const
{
	if (!CharOwner || !CapsuleComponent || !GetWorld())
	{
		return false;
	}

	UWorld* World = GetWorld();
	const float Radius = CapsuleComponent->GetScaledCapsuleRadius();
	const float HalfHeight = CapsuleComponent->GetScaledCapsuleHalfHeight();
	const FVector ActorLocation = CharOwner->GetActorLocation();
	const FVector Forward = CharOwner->GetActorForwardVector().GetSafeNormal2D();
	const FVector WallNormal = (-Forward).GetSafeNormal();
	const FVector Up = FVector::UpVector;

	const float ScanDistance = bTryVaultEverything ? 150.f : 120.f;
	const FVector Above = ActorLocation + Forward * (ScanDistance + Radius) + Up * (HalfHeight + 320.f);
	const FVector Below = Above - Up * 700.f;

	FHitResult TopHit;
	if (!World->LineTraceSingleByChannel(TopHit, Above, Below, ECC_Visibility, GetQueryParams()))
	{
		return false;
	}

	// Only an up-facing surface can be an obstacle top.
	if (TopHit.ImpactNormal.Z < 0.5f)
	{
		return false;
	}

	float TopZ = TopHit.ImpactPoint.Z;
	const float FeetZ = ActorLocation.Z - HalfHeight;
	if (TopZ - FeetZ < FMath::Max(1.f, TraversalHeightTreshaold))
	{
		return false;
	}

	auto HasTopAt = [&](const FVector& HorizontalPoint, FHitResult& OutTop) -> bool
	{
		FHitResult LocalHit;
		if (!World->LineTraceSingleByChannel(LocalHit, HorizontalPoint + Up * 15.f, HorizontalPoint - Up * 80.f, ECC_Visibility, GetQueryParams()))
		{
			return false;
		}
		if (LocalHit.ImpactNormal.Z < 0.5f)
		{
			return false;
		}
		if (FMath::Abs(LocalHit.ImpactPoint.Z - TopZ) > 18.f)
		{
			return false;
		}
		OutTop = LocalHit;
		return true;
	};

	// Walk towards the actor to find the near (front) edge of the top surface.
	FVector FrontPoint = TopHit.ImpactPoint;
	const int32 MaxSteps = 40;
	for (int32 i = 0; i < MaxSteps; ++i)
	{
		const FVector Candidate = FrontPoint - Forward * 4.f;
		FHitResult IterHit;
		if (!HasTopAt(Candidate, IterHit))
		{
			break;
		}
		FrontPoint = IterHit.ImpactPoint;
	}

	// Walk away from the actor to find the far (back) edge of the top surface.
	FVector BackPoint = TopHit.ImpactPoint;
	bool bHasBackEdge = false;
	for (int32 i = 0; i < MaxSteps; ++i)
	{
		const FVector Candidate = BackPoint + Forward * 4.f;
		FHitResult IterHit;
		if (!HasTopAt(Candidate, IterHit))
		{
			break;
		}
		BackPoint = IterHit.ImpactPoint;
		bHasBackEdge = (FVector::Dist2D(FrontPoint, BackPoint) > 10.f);
	}

	OutResult.bHasFrontLedge = true;
	OutResult.FrontLedgeLocation = FrontPoint + Up * 0.5f;
	OutResult.FrontLedgeNormal = WallNormal;
	OutResult.bHasBackLedge = bHasBackEdge;
	OutResult.BackLedgeLocation = BackPoint;
	OutResult.BackLedgeNormal = Forward;
	OutResult.ObstacleHeight = FMath::Abs(FrontPoint.Z - FeetZ);
	OutResult.ObstacleDepth = FVector::Dist2D(FrontPoint, BackPoint);

	OutResult.bHasBackFloor = false;
	OutResult.BackLedgeHeight = 0.f;
	if (OutResult.bHasBackLedge)
	{
		const FVector FloorStart = BackPoint + Forward * (Radius + 12.f) + Up * 18.f;
		const FVector FloorEnd = FloorStart - Up * 500.f;
		FHitResult FloorHit;
		if (World->LineTraceSingleByChannel(FloorHit, FloorStart, FloorEnd, ECC_Visibility, GetQueryParams()) && FloorHit.ImpactNormal.Z > 0.5f)
		{
			OutResult.bHasBackFloor = true;
			OutResult.BackFloorLocation = FloorHit.ImpactPoint;
			OutResult.BackLedgeHeight = FMath::Abs(BackPoint.Z - FloorHit.ImpactPoint.Z);
		}
	}

	if (bShowDebug || DrawDebugLevel > 0)
	{
		DrawDebugSphere(World, FrontPoint, 10.f, 12, FColor::Green, false, DebugDuration);
		if (OutResult.bHasBackLedge)
		{
			DrawDebugSphere(World, BackPoint, 10.f, 12, FColor::Blue, false, DebugDuration);
		}
	}
	return true;
}

bool UHyperMotionMatchingComponent::GenericTryTraversal(FHyperTraversalCheckInputs& InOutInputs, FHyperTraversalCheckResult& OutResult) const
{
	if (!bTryVaultEverything)
	{
		return false;
	}

	FHitResult DummyHit;
	DummyHit.ImpactNormal = -CharOwner->GetActorForwardVector().GetSafeNormal2D();
	return ComputeLedgeData(DummyHit, OutResult);
}

EHyperMMTraversalActionType UHyperMotionMatchingComponent::SelectActionType(const FHyperTraversalCheckResult& Traversal) const
{
	if (Traversal.bHasFrontLedge && Traversal.bHasBackLedge)
	{
		return EHyperMMTraversalActionType::Hurdle;
	}
	if (Traversal.bHasFrontLedge && Traversal.bHasBackFloor)
	{
		return EHyperMMTraversalActionType::Vault;
	}
	if (Traversal.bHasFrontLedge && Traversal.ObstacleHeight >= TraversalHeightTreshaold && Traversal.ObstacleHeight <= MaxMantleHeight)
	{
		return EHyperMMTraversalActionType::Mantle;
	}
	return EHyperMMTraversalActionType::None;
}

bool UHyperMotionMatchingComponent::SelectActionTypeAndMontages(FHyperTraversalCheckResult& InOutTraversal, TArray<TObjectPtr<UAnimMontage>>& OutMontages) const
{
	OutMontages.Reset();

	if (TraversalAnimationsChooserTable)
	{
		FHyperTraversalChooserInputs ChooserInputs;
		ChooserInputs.ActionType = InOutTraversal.ActionType;
		ChooserInputs.Gait = Gait;
		ChooserInputs.Speed = CharacterMovement ? CharacterMovement->Velocity.Size2D() : 0.f;
		ChooserInputs.MovementMode = CharacterMovement ? TEnumAsByte<EMovementMode>(CharacterMovement->MovementMode) : TEnumAsByte<EMovementMode>(MOVE_None);
		ChooserInputs.bHasFrontLedge = InOutTraversal.bHasFrontLedge;
		ChooserInputs.bHasBackLedge = InOutTraversal.bHasBackLedge;
		ChooserInputs.bHasBackFloor = InOutTraversal.bHasBackFloor;
		ChooserInputs.ObstacleHeight = InOutTraversal.ObstacleHeight;
		ChooserInputs.ObstacleDepth = InOutTraversal.ObstacleDepth;
		ChooserInputs.BackLedgeHeight = InOutTraversal.BackLedgeHeight;

		FHyperTraversalChooserOutputs ChooserOutputs;
		FChooserEvaluationContext Context = UChooserFunctionLibrary::MakeChooserEvaluationContext();
		Context.AddStructParam(ChooserInputs);
		Context.AddStructParam(ChooserOutputs);

		const TArray<UObject*> MontageObjects = UChooserFunctionLibrary::EvaluateObjectChooserBaseMulti(
			Context, UChooserFunctionLibrary::MakeEvaluateChooser(TraversalAnimationsChooserTable), UAnimMontage::StaticClass());

		for (UObject* Object : MontageObjects)
		{
			if (UAnimMontage* Montage = Cast<UAnimMontage>(Object))
			{
				OutMontages.Add(Montage);
			}
		}

		if (ChooserOutputs.ActionType != EHyperMMTraversalActionType::None)
		{
			InOutTraversal.ActionType = ChooserOutputs.ActionType;
		}
		if (OutMontages.IsEmpty() && !ChooserOutputs.Montages.IsEmpty())
		{
			OutMontages = ChooserOutputs.Montages;
		}
	}

	if (OutMontages.IsEmpty())
	{
		if (const FHyperTraversalMontageSet* Set = FallbackTraversalMontages.Find(InOutTraversal.ActionType))
		{
			OutMontages = Set->Montages;
		}
	}

	return !OutMontages.IsEmpty();
}

bool UHyperMotionMatchingComponent::TryTraversalAction(const FHyperTraversalCheckInputs& Inputs, bool& bTraversalCheckFailed, bool& bMontageSelectionFailed)
{
	bTraversalCheckFailed = true;
	bMontageSelectionFailed = false;

	if (!CharOwner || !CharacterMovement || !CapsuleComponent || !GetWorld())
	{
		return false;
	}

	FHyperTraversalCheckInputs WorkInputs = Inputs;
	if (WorkInputs.TraceForwardDistance <= 0.f || WorkInputs.TraceRadius <= 0.f || WorkInputs.TraceHalfHeight <= 0.f || WorkInputs.TraceForwardDirection.IsNearlyZero())
	{
		const FHyperTraversalCheckInputs FallbackInputs = GetTraversalCheckInputs();
		if (FallbackInputs.TraceForwardDistance <= 0.f)
		{
			WorkInputs.TraceForwardDirection = CharOwner->GetActorForwardVector();
			WorkInputs.TraceForwardDistance = 120.f;
			WorkInputs.TraceRadius = 30.f;
			WorkInputs.TraceHalfHeight = 60.f;
		}
		else
		{
			WorkInputs = FallbackInputs;
		}
	}

	UWorld* World = GetWorld();
	const FVector ActorLocation = CharOwner->GetActorLocation();
	const FVector Start = ActorLocation + WorkInputs.TraceOriginOffset;
	const FVector End = Start + WorkInputs.TraceForwardDirection.GetSafeNormal() * WorkInputs.TraceForwardDistance + WorkInputs.TraceEndOffset;

	FHitResult Hit;
	bool bHasValidResult = false;
	FHyperTraversalCheckResult NewResult;

	if (SweepTrace(World, Hit, Start, End, WorkInputs.TraceRadius, WorkInputs.TraceHalfHeight, ECC_Visibility) && Hit.bBlockingHit && !Hit.bStartPenetrating)
	{
		NewResult.HitComponent = Hit.GetComponent();
		bHasValidResult = ComputeLedgeData(Hit, NewResult);
	}

	if (!bHasValidResult && bTryVaultEverything)
	{
		FHyperTraversalCheckResult GenericResult;
		if (GenericTryTraversal(WorkInputs, GenericResult))
		{
			NewResult = GenericResult;
			bHasValidResult = true;
		}
	}

	if (!bHasValidResult || !NewResult.bHasFrontLedge)
	{
		// Drop the transient result rather than replicating a failed probe.
		return false;
	}

	// HasRoom: sweep the capsule from actor location to a point above the front ledge.
	const float Radius = CapsuleComponent->GetScaledCapsuleRadius();
	const float HalfHeight = CapsuleComponent->GetScaledCapsuleHalfHeight();
	const FVector HasRoomPoint = NewResult.FrontLedgeLocation + NewResult.FrontLedgeNormal * (Radius + 2.f) + FVector::UpVector * (HalfHeight + 2.f);
	FHitResult RoomHit;
	if (SweepTrace(World, RoomHit, ActorLocation, HasRoomPoint, Radius, HalfHeight, ECC_Visibility) && (RoomHit.bBlockingHit || RoomHit.bStartPenetrating))
	{
		NewResult.bHasFrontLedge = false;
		return false;
	}

	NewResult.ObstacleHeight = CalculateObstacleHeight(ActorLocation, HalfHeight, NewResult.FrontLedgeLocation);
	NewResult.ActionType = SelectActionType(NewResult);
	if (NewResult.ActionType == EHyperMMTraversalActionType::None)
	{
		return false;
	}

	TArray<TObjectPtr<UAnimMontage>> ValidMontages;
	if (!SelectActionTypeAndMontages(NewResult, ValidMontages) || ValidMontages.IsEmpty())
	{
		bTraversalCheckFailed = false;
		bMontageSelectionFailed = true;
		return false;
	}

	NewResult.ChosenMontage = ValidMontages[0];
	NewResult.PlayRate = 1.f;
	NewResult.StartTime = 0.f;

	// Apply on the detecting machine, then let the Server RPC replicate it to the authority/other clients.
	TraversalResult = NewResult;
	PerformTraversalAction();
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		Traversal_Server(NewResult);
	}

	bTraversalCheckFailed = false;
	bMontageSelectionFailed = false;
	return true;
}

void UHyperMotionMatchingComponent::OnTraversalStart()
{
	if (CharacterMovement)
	{
		CharacterMovement->bIgnoreClientMovementErrorChecksAndCorrection = true;
		CharacterMovement->bServerAcceptClientAuthoritativePosition = true;
	}
}

void UHyperMotionMatchingComponent::OnTraversalEnd()
{
	if (CharacterMovement)
	{
		CharacterMovement->bIgnoreClientMovementErrorChecksAndCorrection = false;
		CharacterMovement->bServerAcceptClientAuthoritativePosition = false;
	}
}

void UHyperMotionMatchingComponent::UpdateWarpTargets()
{
	if (!MotionWarping)
	{
		return;
	}

	if (TraversalResult.bHasFrontLedge)
	{
		const FRotator FrontRotation = FRotationMatrix::MakeFromX(-TraversalResult.FrontLedgeNormal).Rotator();
		MotionWarping->AddOrUpdateWarpTargetFromLocationAndRotation(NFrontLedgeTarget, TraversalResult.FrontLedgeLocation + FVector(0.f, 0.f, 0.5f), FrontRotation);
	}

	if ((TraversalResult.ActionType == EHyperMMTraversalActionType::Hurdle || TraversalResult.ActionType == EHyperMMTraversalActionType::Vault) && TraversalResult.bHasBackLedge)
	{
		const FRotator BackRotation = FRotationMatrix::MakeFromX(TraversalResult.BackLedgeNormal).Rotator();
		MotionWarping->AddOrUpdateWarpTargetFromLocationAndRotation(NBackLedgeTarget, TraversalResult.BackLedgeLocation, BackRotation);
	}
	else
	{
		MotionWarping->RemoveWarpTarget(NBackLedgeTarget);
	}

	if (TraversalResult.ActionType == EHyperMMTraversalActionType::Vault && TraversalResult.bHasBackFloor)
	{
		MotionWarping->AddOrUpdateWarpTargetFromLocation(NBackFloorTarget, TraversalResult.BackFloorLocation);
	}
	else
	{
		MotionWarping->RemoveWarpTarget(NBackFloorTarget);
	}
}

void UHyperMotionMatchingComponent::PerformTraversalAction()
{
	if (!CharOwner || !CharacterMovement || !TraversalResult.ChosenMontage || bDoingTraversalAction)
	{
		return;
	}

	UpdateWarpTargets();
	OnTraversalStart();

	UAnimInstance* AnimInstance = Mesh ? Mesh->GetAnimInstance() : nullptr;
	if (!AnimInstance)
	{
		OnTraversalEnd();
		return;
	}

	TraversalAnimInstance = AnimInstance;
	AnimInstance->OnMontageEnded.AddUniqueDynamic(this, &UHyperMotionMatchingComponent::HandleMontageEnded);

	const float MontageLength = AnimInstance->Montage_Play(TraversalResult.ChosenMontage, TraversalResult.PlayRate, EMontagePlayReturnType::MontageLength, TraversalResult.StartTime, false);
	if (MontageLength <= 0.f)
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &UHyperMotionMatchingComponent::HandleMontageEnded);
		OnTraversalEnd();
		return;
	}

	bDoingTraversalAction = true;
	bHasPendingTraversalEnd = false;

	if (CapsuleComponent && TraversalResult.HitComponent)
	{
		CapsuleComponent->IgnoreComponentWhenMoving(TraversalResult.HitComponent, true);
	}
	CharacterMovement->SetMovementMode(MOVE_Flying);
}

void UHyperMotionMatchingComponent::HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (!bDoingTraversalAction || Montage != TraversalResult.ChosenMontage)
	{
		return;
	}

	// The sample intentionally performs no completion handling for interrupted montages.
	if (bInterrupted)
	{
		return;
	}

	FinishTraversal();
}

void UHyperMotionMatchingComponent::FinishTraversal()
{
	bDoingTraversalAction = false;

	if (CapsuleComponent && TraversalResult.HitComponent)
	{
		CapsuleComponent->IgnoreComponentWhenMoving(TraversalResult.HitComponent, false);
	}

	if (CharacterMovement)
	{
		CharacterMovement->SetMovementMode(MOVE_Walking);
	}

	if (UAnimInstance* AnimInstance = TraversalAnimInstance.Get())
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &UHyperMotionMatchingComponent::HandleMontageEnded);
	}
	TraversalAnimInstance.Reset();

	SetTimerForTraversalEnd();
}

void UHyperMotionMatchingComponent::SetTimerForTraversalEnd()
{
	if (!GetWorld())
	{
		OnTraversalEnd();
		return;
	}

	bHasPendingTraversalEnd = true;
	FTimerDelegate EndDelegate = FTimerDelegate::CreateUObject(this, &UHyperMotionMatchingComponent::OnTraversalEnd);
	GetWorld()->GetTimerManager().SetTimer(TraversalEndTimerHandle, EndDelegate, FMath::Max(0.01f, IgnoreCorrectionsDelay), false);
}

void UHyperMotionMatchingComponent::Traversal_Server_Implementation(FHyperTraversalCheckResult TraversalRep)
{
	TraversalResult = TraversalRep;
	PerformTraversalAction();
}

void UHyperMotionMatchingComponent::OnRep_TraversalResult()
{
	// The local detecting client already started the action; do not start it twice when the server echo arrives.
	if (!bDoingTraversalAction)
	{
		PerformTraversalAction();
	}
}

void UHyperMotionMatchingComponent::HandleCharacterMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity)
{
	UpdatedMovementSimulated(OldVelocity);
}

void UHyperMotionMatchingComponent::UpdatedMovementSimulated(const FVector& OldVelocity)
{
	if (!CharacterMovement)
	{
		return;
	}

	const bool bNowOnGround = CharacterMovement->IsMovingOnGround();
	if (bNowOnGround != bWasMovingOnGroundLastFrame_Simulated)
	{
		if (bNowOnGround)
		{
			LandVelocity = OldVelocity;
			bJustLanded = true;
			PlayAudioEvent(GetLandFoleyTag(), FMath::GetMappedRangeValueClamped(FVector2D(-900.f, -500.f), FVector2D(1.5f, 0.5f), OldVelocity.Z));
		}
		else
		{
			HandleJumped();
		}
	}
	bWasMovingOnGroundLastFrame_Simulated = bNowOnGround;
}

void UHyperMotionMatchingComponent::HandleLanded(const FHitResult& Hit)
{
	LandVelocity = CharacterMovement ? CharacterMovement->Velocity : FVector::ZeroVector;
	bJustLanded = true;
	PlayAudioEvent(GetLandFoleyTag(), FMath::GetMappedRangeValueClamped(FVector2D(-900.f, -500.f), FVector2D(1.5f, 0.5f), LandVelocity.Z));
}

void UHyperMotionMatchingComponent::HandleJumped()
{
	bJustLanded = false;
	const float GroundSpeedBeforeJump = CharacterMovement ? CharacterMovement->Velocity.Size2D() : 0.f;
	PlayAudioEvent(GetJumpFoleyTag(), FMath::GetMappedRangeValueClamped(FVector2D(0.f, 500.f), FVector2D(0.5f, 1.f), GroundSpeedBeforeJump));
}

void UHyperMotionMatchingComponent::HandleWalkingOffLedge(const FVector& PreviousFloorImpactNormal, const FVector& PreviousFloorContactNormal, const FVector& PreviousLocation, float TimeDelta)
{
	if (CharOwner)
	{
		CharOwner->UnCrouch();
	}
}

void UHyperMotionMatchingComponent::PlayAudioEvent(const FGameplayTag& EventTag, float VolumeMultiplier)
{
	USoundBase* Sound = nullptr;
	if ((GetJumpFoleyTag().IsValid() && EventTag.MatchesTag(GetJumpFoleyTag())) || EventTag.ToString().Contains(TEXT("Jump")))
	{
		Sound = JumpSound;
	}
	else if ((GetLandFoleyTag().IsValid() && EventTag.MatchesTag(GetLandFoleyTag())) || EventTag.ToString().Contains(TEXT("Land")))
	{
		Sound = LandSound;
	}

	if (Sound && CharOwner)
	{
		UGameplayStatics::PlaySoundAtLocation(this, Sound, CharOwner->GetActorLocation(), VolumeMultiplier);
	}
}
