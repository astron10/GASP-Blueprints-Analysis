// Copyright (C) Developed by Pask, Published by Dark Tower Interactive SRL 2026. All Rights Reserved.

#pragma once

#include "HyperActionTypes.h"
#include "HyperCCTypes.h"
#include "Animation/HyperAnimTypes.h"
#include "Animation/AnimInstance.h"
#include "CoreMinimal.h"
#include <GameplayTagContainer.h>

#include "HyperAnimInstance.generated.h"

class UHyperRiderLayer;
class UHyperOverlayLayer;
class UHyperClimbingLayer;

// Delegate declarations - fired when movesets/overlays change
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovesetChanged, FGameplayTag, NewMovesetTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOverlayChanged, FGameplayTag, NewOverlayTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRiderLayerChanged, FGameplayTag, NewRiderLayerTag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClimbingLayerChanged, bool, bIsActive);


/**
 * Animation instance class for Hyper characters
 * Handles locomotion states, movement data, overlays, and movesets.
 */
UCLASS()
class HYPERCHARACTERCONTROLLER_API UHyperAnimInstance : public UAnimInstance {
    GENERATED_BODY()

public:
    UHyperAnimInstance();

    /* Returns the movement direction in degrees */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE float GetDirection()  const{ return Direction; }

    /* Returns the normalized movement speed (0..1) */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE float GetNormalizedSpeed() const { return NormalizedSpeed; }

    /* Returns the normalized swim speed (0..1) */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE float GetNormalizedSwimSpeed() const { return NormalizedSwimSpeed; }

    /* Returns the raw movement speed */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE float GetSpeed() const { return Speed; }

    /* Returns the turn rate value */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE float GetTurnRate() const { return TurnRate; }

    /* Checks if this anim instance belongs to the local player */
    UFUNCTION(BlueprintPure, Category = Hyper)
    bool IsLocalPlayer() const;

    /* Returns the owning controller's rotation */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FRotator GetOwnerControllerRotation() const;

    /* Returns the current locomotion state */
    UFUNCTION(BlueprintPure, Category = Hyper)
    ELocomotionState GetCurrentLocomotionState() const;

    /* Returns the target locomotion state (transition) */
    UFUNCTION(BlueprintPure, Category = Hyper)
    ELocomotionState GetTargetLocomotionState() const;

    /* Returns whether the character is crouching */
    UFUNCTION(BlueprintPure, Category = Hyper)
    bool GetIsCrouching() const;

    /* Returns true if the character is in air */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE bool GetIsInAir() const { return bIsInAir; }

    // MOVESETS
    /* Retrieves the animation overlay matching the given tag */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    bool GetAnimationOverlay(const FGameplayTag& tag, FOverlayLayer& outOverlay);

    /* Sets the current animation overlay */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetAnimationOverlay(const FGameplayTag& overlayTag);

    /* Sets the riding layer overlay */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetRidingLayer(const FGameplayTag& overlayTag);

    /* Sets the current moveset */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetMoveset(const FGameplayTag& MovesetTag);

    /* Removes the current overlay and resets to none */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void RemoveOverlay();

    /* Returns the current moveset instance */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE UHyperMovesetLayer* GetCurrentMoveset() const { return currentMovesetInstance; }

    /* Retrieves a moveset by tag */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    bool GetMovesetByTag(const FGameplayTag& movesetTag, FMoveset& outMoveset) const;

    /* Returns the current moveset tag */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE FGameplayTag GetCurrentMovesetTag() const { return currentMoveset.TagName; }

    /* Returns the current overlay tag */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE FGameplayTag GetCurrentOverlay() const { return currentOverlay.TagName; }

    /* Resets to the default moveset */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void ResetToDefaultMoveset();

    /* Resets to the default overlay */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void ResetToDefaultOverlay();

    /**
     * Populates the animation layer tables (MovesetLayers, OverlayLayers, RiderLayers, IKLayer,
     * ClimbingLayer) from an HyperAnimsetDataAsset. Only non-empty arrays / valid classes from the
     * asset overwrite the existing tables; unset entries are left untouched.
     *
     * This is a pure designer-data initialisation call — it does NOT change the currently active
     * moveset or overlay. Active layer selection remains driven by equipment/weapon logic through
     * UHyperCharacterMovementComponent as usual.
     */
    UFUNCTION(BlueprintCallable, Category = "Hyper|Movesets")
    void ApplyAnimset(class UHyperAnimsetDataAsset* AnimsetData);

    // CLIMBING LAYER
    /* Activates the climbing animation layer */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void ActivateClimbingLayer();

    /* Deactivates the climbing animation layer */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void DeactivateClimbingLayer();

    /* Returns the current climbing layer instance */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE UHyperClimbingLayer* GetCurrentClimbingLayer() const { return currentClimbingInstance; }

    /* Returns whether the climbing layer is currently active */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FORCEINLINE bool IsClimbingLayerActive() const { return currentClimbingInstance != nullptr; }
    // END CLIMBING LAYER

    // END MOVESETS

     // DELEGATES
    /* Broadcast when the moveset changes */
    UPROPERTY(BlueprintAssignable, Category = "Hyper|Events")
    FOnMovesetChanged OnMovesetChanged;

    /* Broadcast when the overlay changes */
    UPROPERTY(BlueprintAssignable, Category = "Hyper|Events")
    FOnOverlayChanged OnOverlayChanged;

    /* Broadcast when the rider layer changes */
    UPROPERTY(BlueprintAssignable, Category = "Hyper|Events")
    FOnRiderLayerChanged OnRiderLayerChanged;

    /* Broadcast when the climbing layer is activated or deactivated */
    UPROPERTY(BlueprintAssignable, Category = "Hyper|Events")
    FOnClimbingLayerChanged OnClimbingLayerChanged;
    // END DELEGATES

    // IK
    /* Returns whether foot IK is enabled */
    UFUNCTION(BlueprintPure, Category = Hyper)
    bool GetEnableFootIK() const { return EnableFootIK; }

    /* Enables or disables foot IK */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetEnableFootIK(bool val) { EnableFootIK = val; }

    /* Returns whether hand IK is enabled */
    UFUNCTION(BlueprintPure, Category = Hyper)
    bool GetEnableHandIK() const { return EnableHandIK; }

    /* Enables or disables hand IK */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetEnableHandIK(bool val) { EnableHandIK = val; }

    /* Returns the desired start direction for locomotion */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    EHyperDirection GetStartDirection() const { return DesiredStartDirection; }

    /* Sets the desired start direction for locomotion */
    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetStartDirection(EHyperDirection val) { DesiredStartDirection = val; }

    /* Returns the current root transform */
    UFUNCTION(BlueprintPure, Category = Hyper)
    FTransform GetRootTrans() const { return RootTrans; }
    // END IK

    virtual void NativeInitializeAnimation() override;

    virtual void NativeBeginPlay() override;

    virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
    // ----- CONFIG ---- //
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Config")
    float IsMovingSpeedThreshold = 0.02f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Config")
    float YawOffsetLimit = 60.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Config")
    float DirectionDeadZone = 10.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Config")
    float LeaningFactor = .5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Config")
    float TurnRateSmoothing = 2.f;

    UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Hyper|Config")
    float AimOffsetInterpSpeed = 10.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (TitleProperty = "TagName"), Category = "Hyper|Movesets")
    TArray<FMoveset> MovesetLayers;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (TitleProperty = "TagName"), Category = "Hyper|Overlays")
    TArray<FOverlayLayer> OverlayLayers;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (TitleProperty = "TagName"), Category = "Hyper|Movesets")
    TArray<FRiderLayer> RiderLayers;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Movesets")
    TSubclassOf<class UHyperIKLayer> IKLayer;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Movesets")
    TSubclassOf<class UHyperClimbingLayer> ClimbingLayer;

    // ----- READ ONLY VARIABLES ---- //
    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movesets")
    FMoveset currentMoveset;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movesets")
    FOverlayLayer currentOverlay;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movesets")
    FRiderLayer currentRiderLayer;

    // Instances
    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    UHyperMovesetLayer* currentMovesetInstance;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    UHyperOverlayLayer* currentOverlayInstance;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    UHyperRiderLayer* currentRiderInstance;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    UHyperClimbingLayer* currentClimbingInstance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateMovementData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateLocationData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateRotationData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateSpeedData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateAccelerationData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateAimData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateJumpData = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hyper|Updates")
    bool bUpdateLeaningData = true;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    bool bCanUseAdditive = false;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsCrouching;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bWasCrouching;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bCrouchChanged;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsOnGround;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsWalking;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bWasWalking;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bWalkStateChanged;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsStrafing;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsSwimming;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Movement")
    bool bIsClimbing;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Location")
    float Displacement = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Location")
    float DisplacementDelta = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Location")
    FVector OwnerLocation;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Rotation")
    FRotator OwnerRotation;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Rotation")
    FRotator ControlRotation;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Rotation")
    FRotator PreviousRotation;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Rotation")
    float YawSpeed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Rotation")
    float YawDelta = 0.f;

    UPROPERTY(BlueprintReadWrite, Category = "Hyper|Rotation")
    float YawOffset = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    bool bWasMoving;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    bool bIsMoving;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float Direction = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float DirectionWithOffset = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float Speed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float DeltaInputDirection = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float NormalizedSpeed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float PreviousSpeed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    float NormalizedSwimSpeed = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    FVector WorldSpeed;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    FVector WorldSpeed2D;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    FVector LocalSpeed2D;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    EHyperDirection SpeedDirection;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    EHyperDirection SpeedDirectionWithOffset;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    EHyperDirection LastSpeedDirection;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Velocity")
    EHyperDirection LastSpeedDirectionWithOffset;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|AimOffset")
    FVector2D AimOffset;

    UPROPERTY(BlueprintReadWrite, Category = "Hyper|AimOffset")
    FTransform RootTrans;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|AimOffset")
    float TurnRate;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Jump")
    bool bIsInAir;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Jump")
    bool bIsJumping;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Jump")
    bool bIsFalling;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Jump")
    float GroundDistance = -1.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Jump")
    float TimeToApex = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    bool bIsAccelerating;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    float Acceleration = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    FVector Acceleration2D;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    FVector NormalizedAccel;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    FVector LocalAccel2D;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    FVector PivotDirection;

    UPROPERTY(BlueprintReadWrite, Category = "Hyper|Acceleration")
    float TimeSinceLastPivot;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    EHyperDirection AccelerationDirection;

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Leaning")
    float LeanAngle;

    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Hyper|IK")
    bool EnableFootIK;

    UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Hyper|IK")
    bool EnableHandIK;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    class ACharacter* CharacterOwner;

    UPROPERTY(BlueprintReadOnly, Category = Hyper)
    class UHyperCharacterMovementComponent* MovementComp;
    // ----- END READ ONLY VARIABLES ---- //

    // ----- END CONFIG ---- //

    UFUNCTION(BlueprintCallable, Category = Hyper)
    void SetTurnInPlaceYawOffset(float inYawOffset);

    UFUNCTION(BlueprintNativeEvent, Category = Hyper)
    EHyperDirection GetDirectionFromAngle(float angle, EHyperDirection currentDirection, bool bUseCurrentDirection);

    UPROPERTY(BlueprintReadOnly, Category = "Hyper|Acceleration")
    EHyperDirection DesiredStartDirection;

private:
    void SetReferences();

    void UpdateLeaning(float deltatime);
    void UpdateLocation(float deltatime);
    void UpdateRotation(float deltatime);
    void UpdateVelocity(float deltatime);

    void UpdateAimData(float deltatime);
    void UpdateAcceleration(float deltatime);
    void UpdateStateData(float deltatime);
    void UpdateJump(float deltatime);

    FVector CalculateRelativeAccelerationAmount() const;

    UFUNCTION()
    void HandleTargetLocomotionStateChanged(ELocomotionState newState);
};
