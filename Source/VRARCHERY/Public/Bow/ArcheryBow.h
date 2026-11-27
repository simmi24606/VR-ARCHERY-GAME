#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "TimerManager.h"

#include "ArcheryBow.generated.h"


class UBoxComponent;
class UPoseableMeshComponent;
class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;

class UBowPoseComponent;
class UBowAimComponent;

class AArcheryArrow;
class AArcheryStringHandle;
class AArcheryGameManager;

class USoundBase;
class UNiagaraSystem;


UCLASS()
class VRARCHERY_API AArcheryBow : public AActor
{
    GENERATED_BODY()


public:

    AArcheryBow();

    virtual void Tick(float DeltaTime) override;


protected:

    virtual void BeginPlay() override;

    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;


public:

    // =========================================================
    // COMPONENTS
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<UBoxComponent> BowGrabCollision;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<UPoseableMeshComponent> BowMesh;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<USceneComponent> NockPoint;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<USceneComponent> ArrowRestPoint;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<USphereComponent> NockZone;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|String"
    )
    TObjectPtr<UStaticMeshComponent> TopStringVisual;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|String"
    )
    TObjectPtr<UStaticMeshComponent> BottomStringVisual;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Aim"
    )
    TObjectPtr<UStaticMeshComponent> AimMarker;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<UBowPoseComponent> BowPose;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Bow|Components"
    )
    TObjectPtr<UBowAimComponent> BowAim;


    // =========================================================
    // STRING HANDLE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|String"
    )
    TSubclassOf<AArcheryStringHandle> StringHandleClass;


    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Bow|String"
    )
    TObjectPtr<AArcheryStringHandle> StringHandle;


    // =========================================================
    // ARROW
    // =========================================================

    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Bow|Arrow"
    )
    TObjectPtr<AArcheryArrow> CurrentArrow;


    // =========================================================
    // GAME MANAGER
    // =========================================================

    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Bow|Game"
    )
    TObjectPtr<AArcheryGameManager> GameManager;


protected:

    // =========================================================
    // HANDLE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Handle"
    )
    FVector HandleCollisionExtent =
        FVector(
            4.0f,
            5.0f,
            11.0f
        );


    // =========================================================
    // NOCK
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Nocking",
        meta = (ClampMin = "1.0")
    )
    float NockZoneRadius = 14.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Nocking"
    )
    float ArrowRestForwardDistance = 50.0f;


    // =========================================================
    // DRAW
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Draw",
        meta = (ClampMin = "1.0")
    )
    float MaximumDrawDistance = 60.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Draw",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float MinimumFireDrawAlpha = 0.10f;


    // =========================================================
    // ARROW POWER
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Arrow",
        meta = (ClampMin = "0.0")
    )
    float MinimumLaunchSpeed = 900.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Arrow",
        meta = (ClampMin = "0.0")
    )
    float MaximumLaunchSpeed = 4500.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Arrow",
        meta = (ClampMin = "0.01")
    )
    float DrawPowerExponent = 1.25f;


    // =========================================================
    // STRING
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|String"
    )
    FName TopStringBone = TEXT("StringTop");


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|String"
    )
    FName BottomStringBone = TEXT("StringBot");


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|String",
        meta = (ClampMin = "0.001")
    )
    float StringThickness = 0.006f;


    // =========================================================
    // AIM
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Aim"
    )
    bool bEnableAimAssist = true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Aim",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float AimMinimumDrawAlpha = 0.05f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Aim"
    )
    float AimPredictionGravityScale = 1.0f;


    // =========================================================
    // SFX
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|SFX"
    )
    TObjectPtr<USoundBase> NockSound;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|SFX"
    )
    TObjectPtr<USoundBase> ReleaseSound;


    // =========================================================
    // VFX
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|VFX"
    )
    TObjectPtr<UNiagaraSystem> ReleaseVFX;


    // =========================================================
    // HAPTICS
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics"
    )
    bool bEnableHaptics = true;


    /*
     * IMPORTANT:
     * EControllerHand is used directly.
     *
     * DO NOT change this back to:
     * TEnumAsByte<EControllerHand>
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics"
    )
    EControllerHand StringHapticHand =
        EControllerHand::Right;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float DrawHapticMinimumAmplitude = 0.05f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float DrawHapticMaximumAmplitude = 0.35f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float DrawHapticFrequency = 0.65f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float NockHapticAmplitude = 0.35f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0")
    )
    float NockHapticDuration = 0.06f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0", ClampMax = "1.0")
    )
    float ReleaseHapticAmplitude = 0.85f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Haptics",
        meta = (ClampMin = "0.0")
    )
    float ReleaseHapticDuration = 0.12f;


    // =========================================================
    // DEBUG
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Bow|Debug"
    )
    bool bDebugNocking = false;


private:

    // =========================================================
    // RUNTIME DATA
    // =========================================================

    FVector RestNockRootLocation =
        FVector::ZeroVector;


    float CurrentDrawAlpha = 0.0f;


    bool bStringWasHeldLastFrame = false;


    bool bTimedHapticActive = false;


    FTimerHandle HapticTimerHandle;


private:

    // =========================================================
    // NOCKING
    // =========================================================

    void TryNockArrow();

    void SyncNockedArrow();


    // =========================================================
    // STRING
    // =========================================================

    void SyncStringHandleToBow();

    void UpdateStringInteraction();

    void ResetStringInteraction();

    void UpdateStringVisual();

    void UpdateStringSegment(
        UStaticMeshComponent* Segment,
        const FVector& Start,
        const FVector& End
    );


    // =========================================================
    // FIRING
    // =========================================================

    void FireCurrentArrow();

    float CalculateCurrentLaunchSpeed() const;

    FVector CalculateLaunchDirection() const;


    // =========================================================
    // AIM
    // =========================================================

    void UpdateAimAssist();


    // =========================================================
    // TRANSFORMS
    // =========================================================

    FVector GetRestNockWorldLocation() const;


    // =========================================================
    // HAPTICS
    // =========================================================

    void UpdateDrawHaptics();

    void PlayNockHaptic();

    void PlayReleaseHaptic();

    void PlayTimedHaptic(
        float Frequency,
        float Amplitude,
        float Duration
    );

    void StopTimedHaptic();

    void StopHaptics();


    // =========================================================
    // SFX / VFX
    // =========================================================

    void PlayNockEffects();

    void PlayReleaseEffects(
        const FVector& LaunchDirection
    );
};