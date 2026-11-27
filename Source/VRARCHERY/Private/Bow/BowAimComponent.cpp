#include "Bow/BowAimComponent.h"

#include "Components/SceneComponent.h"

#include "DrawDebugHelpers.h"

#include "Engine/World.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"


UBowAimComponent::UBowAimComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


// =============================================================
// INITIALIZE
// =============================================================

void UBowAimComponent::InitializeAim(
    USceneComponent* InAimMarker
)
{
    AimMarker = InAimMarker;


    if (IsValid(AimMarker.Get()))
    {
        AimMarker->SetVisibility(
            false,
            true
        );


        AimMarker->SetHiddenInGame(
            true
        );
    }
}


// =============================================================
// UPDATE BALLISTIC AIM
// =============================================================

void UBowAimComponent::UpdateBallisticAim(
    const FVector& StartWorld,
    const FVector& DirectionWorld,
    const float LaunchSpeed,
    const float GravityScale,
    const bool bShouldShow
)
{
    if (
        !bAimAssistEnabled
        ||
        !bShouldShow
        ||
        !IsValid(AimMarker.Get())
    )
    {
        HideAim();

        return;
    }


    UWorld* World =
        GetWorld();


    if (!World)
    {
        HideAim();

        return;
    }


    const FVector SafeDirection =
        DirectionWorld.GetSafeNormal();


    if (
        SafeDirection.IsNearlyZero()
        ||
        LaunchSpeed <= KINDA_SMALL_NUMBER
    )
    {
        HideAim();

        return;
    }


    // =========================================================
    // START LOCATION
    // =========================================================

    const FVector PredictionStart =
        StartWorld
        +
        SafeDirection
        *
        PredictionStartOffset;


    // =========================================================
    // LAUNCH VELOCITY
    // =========================================================

    const FVector LaunchVelocity =
        SafeDirection
        *
        LaunchSpeed;


    // =========================================================
    // GRAVITY
    // =========================================================

    /*
     * The actual arrow uses:
     *
     * ProjectileGravityScale
     *
     * Therefore prediction must use:
     *
     * WorldGravityZ * GravityScale
     */
    const float WorldGravityZ =
        World->GetGravityZ();


    const float PredictionGravityZ =
        WorldGravityZ
        *
        GravityScale;


    // =========================================================
    // PREDICTION PARAMETERS
    // =========================================================

    FPredictProjectilePathParams PredictParams;


    PredictParams.StartLocation =
        PredictionStart;


    PredictParams.LaunchVelocity =
        LaunchVelocity;


    PredictParams.bTraceWithCollision =
        true;


    PredictParams.bTraceWithChannel =
        true;


    PredictParams.TraceChannel =
        PredictionTraceChannel;


    PredictParams.ProjectileRadius =
        PredictionProjectileRadius;


    PredictParams.MaxSimTime =
        MaxPredictionTime;


    PredictParams.SimFrequency =
        SimulationFrequency;


    PredictParams.OverrideGravityZ =
        PredictionGravityZ;


    PredictParams.bTraceComplex =
        false;


    /*
     * Ignore the bow itself.
     */
    if (AActor* OwnerActor = GetOwner())
    {
        PredictParams.ActorsToIgnore.Add(
            OwnerActor
        );
    }


    // =========================================================
    // PERFORM PREDICTION
    // =========================================================

    FPredictProjectilePathResult PredictResult;


    const bool bHit =
        UGameplayStatics::PredictProjectilePath(
            this,
            PredictParams,
            PredictResult
        );


    // =========================================================
    // DEBUG TRAJECTORY
    // =========================================================

    if (
        bShowDebugTrajectory
        &&
        PredictResult.PathData.Num() > 1
    )
    {
        for (
            int32 Index = 0;
            Index < PredictResult.PathData.Num() - 1;
            ++Index
        )
        {
            const FVector A =
                PredictResult.PathData[Index]
                .Location;


            const FVector B =
                PredictResult.PathData[Index + 1]
                .Location;


            DrawDebugLine(
                World,
                A,
                B,
                bHit
                    ? FColor::Green
                    : FColor::Red,
                false,
                0.0f,
                0,
                DebugLineThickness
            );
        }


        const FVector FinalDebugPoint =
            bHit
            ?
            PredictResult.HitResult.ImpactPoint
            :
            PredictResult.PathData.Last().Location;


        DrawDebugSphere(
            World,
            FinalDebugPoint,
            DebugImpactPointSize,
            16,
            bHit
                ? FColor::Green
                : FColor::Red,
            false,
            0.0f,
            0,
            1.5f
        );
    }


    // =========================================================
    // NO COLLISION FOUND
    // =========================================================

    if (
        !bHit
        ||
        !PredictResult.HitResult.bBlockingHit
    )
    {
        HideAim();

        return;
    }


    // =========================================================
    // AIM MARKER
    // =========================================================

    const FVector MarkerLocation =
        PredictResult.HitResult.ImpactPoint
        +
        PredictResult.HitResult.ImpactNormal
        *
        SurfaceOffset;


    AimMarker->SetWorldLocation(
        MarkerLocation
    );


    AimMarker->SetWorldRotation(
        PredictResult
        .HitResult
        .ImpactNormal
        .Rotation()
    );


    const float SafeScale =
        FMath::Max(
            AimMarkerScale,
            0.001f
        );


    AimMarker->SetWorldScale3D(
        FVector(
            SafeScale,
            SafeScale,
            SafeScale
        )
    );


    AimMarker->SetHiddenInGame(
        false
    );


    AimMarker->SetVisibility(
        true,
        true
    );
}


// =============================================================
// HIDE
// =============================================================

void UBowAimComponent::HideAim()
{
    if (!IsValid(AimMarker.Get()))
    {
        return;
    }


    AimMarker->SetVisibility(
        false,
        true
    );


    AimMarker->SetHiddenInGame(
        true
    );
}