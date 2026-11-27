#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BowAimComponent.generated.h"

class USceneComponent;

UCLASS(
    ClassGroup=(Archery),
    meta=(BlueprintSpawnableComponent)
)
class VRARCHERY_API UBowAimComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    UBowAimComponent();


    UFUNCTION(BlueprintCallable, Category="Archery|Aim")
    void InitializeAim(
        USceneComponent* InAimMarker
    );


    UFUNCTION(BlueprintCallable, Category="Archery|Aim")
    void UpdateBallisticAim(
        const FVector& StartWorld,
        const FVector& DirectionWorld,
        float LaunchSpeed,
        float GravityScale,
        bool bShouldShow
    );


    UFUNCTION(BlueprintCallable, Category="Archery|Aim")
    void HideAim();


public:

    // =========================================================
    // AIM ENABLE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim"
    )
    bool bAimAssistEnabled = true;


    // =========================================================
    // PROJECTILE PREDICTION
    // =========================================================

    /**
     * Radius used by the virtual projectile sweep.
     *
     * Keep this close to the arrow tip collision radius.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Ballistics",
        meta=(ClampMin="0.0", ClampMax="10.0")
    )
    float PredictionProjectileRadius = 1.5f;


    /**
     * Maximum number of seconds simulated.
     *
     * 3 seconds is normally enough for
     * a training-range bow.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Ballistics",
        meta=(ClampMin="0.1", ClampMax="10.0")
    )
    float MaxPredictionTime = 3.0f;


    /**
     * Number of simulation steps per second.
     *
     * UE recommends roughly 10-30 for this API.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Ballistics",
        meta=(ClampMin="5.0", ClampMax="60.0")
    )
    float SimulationFrequency = 20.0f;


    /**
     * Moves the prediction start slightly ahead
     * of the bow.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Ballistics",
        meta=(ClampMin="0.0", ClampMax="100.0")
    )
    float PredictionStartOffset = 10.0f;


    /**
     * Channel used for predicted collisions.
     *
     * Targets/walls must block Visibility.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Ballistics"
    )
    TEnumAsByte<ECollisionChannel>
        PredictionTraceChannel = ECC_Visibility;


    // =========================================================
    // AIM MARKER
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Marker",
        meta=(ClampMin="0.001", ClampMax="0.2")
    )
    float AimMarkerScale = 0.03f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Marker",
        meta=(ClampMin="0.0", ClampMax="10.0")
    )
    float SurfaceOffset = 1.0f;


    // =========================================================
    // DEBUG
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Debug"
    )
    bool bShowDebugTrajectory = true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Debug",
        meta=(ClampMin="0.5", ClampMax="10.0")
    )
    float DebugLineThickness = 2.5f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Aim|Debug",
        meta=(ClampMin="1.0", ClampMax="30.0")
    )
    float DebugImpactPointSize = 6.0f;


private:

    UPROPERTY()
    TObjectPtr<USceneComponent>
        AimMarker;
};