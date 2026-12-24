// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#include "Animation/HyperAnimInstance.h"
#include "Animation/HyperAnimsetDataAsset.h"
#include "HyperCCFunctionLibrary.h"
#include "Animation/HyperAnimTypes.h"
#include "Animation/HyperIKLayer.h"
#include "Animation/HyperMovesetLayer.h"
#include "Animation/HyperOverlayLayer.h"
#include "Animation/HyperRiderLayer.h"
#include "Animation/HyperClimbingLayer.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequence.h"
#include "Components/HyperAbilitySystemComponent.h"
#include "Components/HyperCharacterMovementComponent.h"
#include "Components/HyperClimbingComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "KismetAnimationLibrary.h"
#include <Animation/AimOffsetBlendSpace1D.h>
#include <GameFramework/CharacterMovementComponent.h>
#include <GameFramework/Pawn.h>
#include <Kismet/KismetMathLibrary.h>
#include <Kismet/KismetSystemLibrary.h>
#include <TimerManager.h>

UHyperAnimInstance::UHyperAnimInstance()
{
	IKLayer = UHyperIKLayer::StaticClass();
}

void UHyperAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	SetReferences();

	bIsMoving = false;
}

void UHyperAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();
	//	ResetToDefaultMoveset();
	//	ResetToDefaultOverlay();
	if (IKLayer && IKLayer != UHyperIKLayer::StaticClass()) {
		LinkAnimClassLayers(IKLayer);
	}
}

void UHyperAnimInstance::SetMoveset(const FGameplayTag& MovesetTag)
{
	FMoveset* movLayer = MovesetLayers.FindByKey(MovesetTag);
	if (movLayer && movLayer->Moveset) {
		if (currentMovesetInstance) {
			currentMovesetInstance->OnDeactivated();
		}
		LinkAnimClassLayers(movLayer->Moveset);
		currentMoveset = *movLayer;
		currentMovesetInstance = Cast<UHyperMovesetLayer>(GetLinkedAnimLayerInstanceByClass(movLayer->Moveset));
		if (currentMovesetInstance) {
			currentMovesetInstance->OnActivated();
		}
		OnMovesetChanged.Broadcast(MovesetTag);
	}
}

bool UHyperAnimInstance::GetAnimationOverlay(const FGameplayTag& tag, FOverlayLayer& outOverlay)
{
	FOverlayLayer* outOv = OverlayLayers.FindByKey(tag);
	if (outOv) {
		outOverlay = *outOv;
		return true;
	}

	return false;
}

void UHyperAnimInstance::SetRidingLayer(const FGameplayTag& mountTag)
{
	FRiderLayer* rider = RiderLayers.FindByKey(mountTag);
	if (rider && rider->RiderLayer) {
		if (currentRiderInstance) {
			currentRiderInstance->OnDeactivated();
		}
		LinkAnimClassLayers(rider->RiderLayer);
		currentRiderLayer = *rider;
		currentRiderInstance = Cast<UHyperRiderLayer>(GetLinkedAnimLayerInstanceByClass(rider->RiderLayer));
		if (currentRiderInstance) {
			currentRiderInstance->OnActivated();
		}
		OnRiderLayerChanged.Broadcast(mountTag);
	}
}

void UHyperAnimInstance::SetAnimationOverlay(const FGameplayTag& overlayTag)
{
	FOverlayLayer* overlay = OverlayLayers.FindByKey(overlayTag);
	if (overlay && overlay->Overlay) {
		RemoveOverlay();
		LinkAnimClassLayers(overlay->Overlay);
		currentOverlay = *overlay;
		currentOverlayInstance = Cast<UHyperOverlayLayer>(GetLinkedAnimLayerInstanceByClass(overlay->Overlay));
		if (currentOverlayInstance) {
			currentOverlayInstance->OnActivated();
		}
		OnOverlayChanged.Broadcast(overlayTag);
	}
	else {
		RemoveOverlay();
	}
}

void UHyperAnimInstance::RemoveOverlay()
{
	if (currentOverlayInstance) {
		currentOverlayInstance->OnDeactivated();
		currentOverlayInstance = nullptr;
	}
	if (currentOverlay.Overlay) {
		UnlinkAnimClassLayers(currentOverlay.Overlay);
	}

	currentOverlay = FOverlayLayer();
	OnOverlayChanged.Broadcast(FGameplayTag());
}

void UHyperAnimInstance::ActivateClimbingLayer()
{
	if (!ClimbingLayer || currentClimbingInstance) {
		return;
	}
	LinkAnimClassLayers(ClimbingLayer);
	currentClimbingInstance = Cast<UHyperClimbingLayer>(GetLinkedAnimLayerInstanceByClass(ClimbingLayer));
	if (currentClimbingInstance) {
		currentClimbingInstance->OnActivated();
	}
	OnClimbingLayerChanged.Broadcast(true);
}

void UHyperAnimInstance::DeactivateClimbingLayer()
{
	if (!currentClimbingInstance) {
		return;
	}
	currentClimbingInstance->OnDeactivated();
	UnlinkAnimClassLayers(ClimbingLayer);
	currentClimbingInstance = nullptr;
	OnClimbingLayerChanged.Broadcast(false);
}

bool UHyperAnimInstance::GetMovesetByTag(const FGameplayTag& movesetTag, FMoveset& outMoveset) const
{
	const FMoveset* outOv = MovesetLayers.FindByKey(movesetTag);
	if (outOv) {
		outMoveset = *outOv;
		return true;
	}

	return false;
}

FVector UHyperAnimInstance::CalculateRelativeAccelerationAmount() const
{
	if (FVector::DotProduct(MovementComp->GetCurrentAcceleration(), WorldSpeed) > 0.0f) {
		const float MaxAcc = CharacterOwner->GetCharacterMovement()->GetMaxAcceleration();
		ensure(MaxAcc != 0.f);
		return OwnerRotation.UnrotateVector(
			MovementComp->GetCurrentAcceleration().GetClampedToMaxSize(MaxAcc) / MaxAcc);
	}

	const float MaxBrakingDec = CharacterOwner->GetCharacterMovement()->GetMaxBrakingDeceleration();
	ensure(MaxBrakingDec != 0.f);
	return OwnerRotation.UnrotateVector(
		MovementComp->GetCurrentAcceleration().GetClampedToMaxSize(MaxBrakingDec) / MaxBrakingDec);
}

void UHyperAnimInstance::HandleTargetLocomotionStateChanged(ELocomotionState newState)
{
	bIsWalking = newState == ELocomotionState::EWalk;
}

void UHyperAnimInstance::SetReferences()
{
	CharacterOwner = Cast<ACharacter>(TryGetPawnOwner());
	if (CharacterOwner) {
		MovementComp = Cast<UHyperCharacterMovementComponent>(CharacterOwner->GetCharacterMovement());
		if (MovementComp) {
			bIsWalking = (MovementComp->GetTargetLocomotionState() == ELocomotionState::EWalk);
		}
		else {
			UE_LOG(LogTemp, Error, TEXT("Owner doesn't have HyperCharachterMovement Comp!!!!"));
		}
	}
}

void UHyperAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (CharacterOwner && MovementComp) {
		if (bUpdateMovementData) {
			UpdateStateData(DeltaSeconds);
		}
		if (bUpdateLocationData) {
			UpdateLocation(DeltaSeconds);
		}
		if (bUpdateRotationData) {
			UpdateRotation(DeltaSeconds);
		}
		if (bUpdateSpeedData) {
			UpdateVelocity(DeltaSeconds);
		}
		if (bUpdateAccelerationData) {
			UpdateAcceleration(DeltaSeconds);
		}
		if (bUpdateAimData) {
			UpdateAimData(DeltaSeconds);
		}
		if (bUpdateJumpData) {
			UpdateJump(DeltaSeconds);
		}
		if (bUpdateLeaningData) {
			UpdateLeaning(DeltaSeconds);
		}
	}
}
void UHyperAnimInstance::UpdateLocation(float deltatime)
{
	DisplacementDelta = UKismetMathLibrary::VSizeXY(GetOwningActor()->GetActorLocation() - OwnerLocation);
	OwnerLocation = GetOwningActor()->GetActorLocation();
	Displacement = UKismetMathLibrary::SafeDivide(DisplacementDelta, deltatime);
}

void UHyperAnimInstance::UpdateRotation(float deltatime)
{
	PreviousRotation = OwnerRotation;
	OwnerRotation = CharacterOwner->GetActorRotation();
	ControlRotation = CharacterOwner->GetControlRotation();
	YawDelta = OwnerRotation.Yaw - PreviousRotation.Yaw;
	YawSpeed = UKismetMathLibrary::SafeDivide(YawDelta, deltatime);
	const FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(OwnerRotation, PreviousRotation);
	const float turn = delta.Yaw;
	TurnRate = FMath::FInterpTo(TurnRate, turn, deltatime, TurnRateSmoothing);
}

void UHyperAnimInstance::UpdateLeaning(float deltatime)
{
	LeanAngle = UKismetMathLibrary::SafeDivide(YawSpeed, deltatime) * 0.01f * UKismetMathLibrary::Abs(NormalizedSpeed) * LeaningFactor;
}

void UHyperAnimInstance::UpdateVelocity(float deltatime)
{
	LastSpeedDirectionWithOffset = SpeedDirectionWithOffset;
	LastSpeedDirection = SpeedDirection;
	PreviousSpeed = Speed;
	bWasMoving = !FMath::IsNearlyZero(Speed, IsMovingSpeedThreshold);
	WorldSpeed = CharacterOwner->GetVelocity();
	Speed = WorldSpeed.Size();
	WorldSpeed2D = WorldSpeed * FVector(1.f, 1.f, 0.f);
	LocalSpeed2D = OwnerRotation.UnrotateVector(WorldSpeed2D);
	Direction = UKismetAnimationLibrary::CalculateDirection(WorldSpeed2D, OwnerRotation);
	DirectionWithOffset = Direction - YawOffset;
	SpeedDirection = GetDirectionFromAngle(Direction, LastSpeedDirection, bWasMoving);
	SpeedDirectionWithOffset = GetDirectionFromAngle(DirectionWithOffset, LastSpeedDirectionWithOffset, bWasMoving);
	NormalizedSpeed = UKismetMathLibrary::SafeDivide(Speed, MovementComp->GetCharacterMaxSpeed());
	if (IsLocalPlayer()) {
		DeltaInputDirection = UKismetAnimationLibrary::CalculateDirection(MovementComp->GetLastInputVector(), CharacterOwner->GetActorRotation());
	}
	else {
		// We don't have inputs on server
		DeltaInputDirection = DirectionWithOffset;
	}
	bIsMoving = !FMath::IsNearlyZero(Speed, IsMovingSpeedThreshold);
	if (bIsSwimming) {
		NormalizedSwimSpeed = UKismetMathLibrary::SafeDivide(Speed, MovementComp->MaxSwimSpeed);
	}
}

bool UHyperAnimInstance::IsLocalPlayer() const
{
	return CharacterOwner->IsLocallyControlled() && CharacterOwner->IsPlayerControlled();
}

FRotator UHyperAnimInstance::GetOwnerControllerRotation() const
{
	return ControlRotation;
}

ELocomotionState UHyperAnimInstance::GetCurrentLocomotionState() const
{
	return MovementComp->GetCurrentLocomotionState();
}

ELocomotionState UHyperAnimInstance::GetTargetLocomotionState() const
{
	return MovementComp->GetTargetLocomotionState();
}

EHyperDirection UHyperAnimInstance::GetDirectionFromAngle_Implementation(float angle, EHyperDirection currentDirection, bool bUseCurrentDirection)
{
	const float absAngle = FMath::Abs(angle);
	float fwdZone = DirectionDeadZone;
	float bwdZone = DirectionDeadZone;

	if (bUseCurrentDirection) {
		switch (currentDirection) {
		case EHyperDirection::Front:
			fwdZone *= 2.f;
			break;
		case EHyperDirection::Back:
			bwdZone *= 2.f;
			break;
		default:
			break;
		}
	}
	if (absAngle <= (45.f + fwdZone)) {
		return EHyperDirection::Front;
	}
	if (absAngle >= (135.f - bwdZone)) {
		return EHyperDirection::Back;
	}
	if (angle > 0.f) {
		return EHyperDirection::Right;
	}
	return EHyperDirection::Left;
}

void UHyperAnimInstance::UpdateAimData(float deltatime)
{
	const FRotator delta = UKismetMathLibrary::NormalizedDeltaRotator(
		CharacterOwner->GetBaseAimRotation(), CharacterOwner->GetActorRotation());

	float yawtarget = delta.Yaw - YawOffset;
	float pitchtarget = delta.Pitch;
	if (yawtarget >= 135.f) {
		if (yawtarget < 90.f) {
			yawtarget = -yawtarget;
		}
		else {
			yawtarget = yawtarget - 180.0f;
		}

		pitchtarget = -pitchtarget;
	}
	else if (yawtarget <= -135.f) {
		if (yawtarget > -90.f) {
			yawtarget = -yawtarget;
		}
		else {
			yawtarget = yawtarget + 180.f;
		}
		pitchtarget = -pitchtarget;
	}

	AimOffset.X = FMath::FInterpTo(
		AimOffset.X, yawtarget, deltatime, AimOffsetInterpSpeed);

	AimOffset.Y = FMath::FInterpTo(AimOffset.Y, pitchtarget, deltatime,
		AimOffsetInterpSpeed);
}

void UHyperAnimInstance::UpdateAcceleration(float deltatime)
{
	Acceleration = MovementComp->GetCurrentAcceleration().Size();
	Acceleration2D = MovementComp->GetCurrentAcceleration() * FVector(1.f, 1.f, 0.f);
	LocalAccel2D = OwnerRotation.UnrotateVector(Acceleration2D);
	bIsAccelerating = Acceleration > 0;
	NormalizedAccel = Acceleration2D;
	NormalizedAccel.Normalize();
	PivotDirection = UKismetMathLibrary::VLerp(PivotDirection, NormalizedAccel, .5f);
	PivotDirection.Normalize();
	const float accelerationAngle = UKismetAnimationLibrary::CalculateDirection(PivotDirection, OwnerRotation);
	AccelerationDirection = UHyperCCFunctionLibrary::GetOppositeDirectionFromAngle(accelerationAngle);
}

void UHyperAnimInstance::UpdateStateData(float deltatime)
{
	bIsOnGround = MovementComp->IsMovingOnGround();
	bWasCrouching = bIsCrouching;
	bIsCrouching = CharacterOwner->bIsCrouched;
	bCrouchChanged = bIsCrouching != bWasCrouching;
	bWalkStateChanged = bWasWalking != bIsWalking;
	bWasWalking = bIsWalking;
	bIsStrafing = MovementComp->IsCharacterStrafing();
	bIsWalking = MovementComp->GetTargetLocomotionState() == ELocomotionState::EWalk; // || MovementComp->GetCurrentLocomotionState() == ELocomotionState::EIdle;
	bIsSwimming = MovementComp->IsSwimming();
	const UHyperClimbingComponent* ClimbComp = CharacterOwner->FindComponentByClass<UHyperClimbingComponent>();
	bIsClimbing = ClimbComp && ClimbComp->IsClimbing();
}

void UHyperAnimInstance::UpdateJump(float deltatime)
{
	// Check if the play is falling?
	bIsJumping = false;
	bIsFalling = false;
	bIsInAir = false;
	if (MovementComp->IsFalling()) {
		if (WorldSpeed.Z > 20.f) {
			bIsJumping = true;
			bIsInAir = true;
		}
		else if (WorldSpeed.Z < -20.f) {
			bIsFalling = true;
			bIsInAir = true;
		}
	}

	const FCharacterGroundInfo& GroundInfo = MovementComp->GetGroundInfo();
	GroundDistance = GroundInfo.GroundDistance;

	if (bIsJumping) {
		TimeToApex = UKismetMathLibrary::SafeDivide(-WorldSpeed.Z, MovementComp->GetGravityZ());
	}
	else {
		TimeToApex = 0.f;
	}
}

bool UHyperAnimInstance::GetIsCrouching() const
{
	return bIsCrouching;
}

void UHyperAnimInstance::ResetToDefaultMoveset()
{
	if (MovementComp) {
		MovementComp->SetCurrentMoveset(UHyperCCFunctionLibrary::GetMovesetTypeTagRoot());

	}
}

void UHyperAnimInstance::ResetToDefaultOverlay()
{
	if (MovementComp) {
		MovementComp->SetCurrentOverlay(UHyperCCFunctionLibrary::GetAnimationOverlayTagRoot());
	}
}

void UHyperAnimInstance::SetTurnInPlaceYawOffset(float inYawOffset)
{
	YawOffset = inYawOffset;
}

void UHyperAnimInstance::ApplyAnimset(UHyperAnimsetDataAsset* AnimsetData)
{
    if (!AnimsetData)
    {
        return;
    }

    // Replace only non-empty tables so a partial animset can act as an overlay.
    if (AnimsetData->MovesetLayers.Num() > 0)
    {
        MovesetLayers = AnimsetData->MovesetLayers;
    }

    // Only override the overlay setup when the animset actually provides one, so a partial
    // animset (or none) does NOT wipe the AnimInstance's own overlay config set in the editor.
    if (AnimsetData->OverlayLayers.Num() > 0)
    {
        OverlayLayers = AnimsetData->OverlayLayers;
    }

    if (AnimsetData->RiderLayers.Num() > 0)
    {
        RiderLayers = AnimsetData->RiderLayers;
    }

    if (AnimsetData->IKLayer)
    {
        IKLayer = AnimsetData->IKLayer;
    }

    if (AnimsetData->ClimbingLayer)
    {
        ClimbingLayer = AnimsetData->ClimbingLayer;
    }
}
