#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "TargetScoringComponent.generated.h"


UCLASS(
    ClassGroup = (Archery),
    meta = (BlueprintSpawnableComponent)
)
class VRARCHERY_API UTargetScoringComponent : public UActorComponent
{
    GENERATED_BODY()


public:

    UTargetScoringComponent();


    /**
     * Calculates the score from a point already converted
     * into TargetCenter LOCAL SPACE.
     *
     * Current target convention:
     *
     * X = horizontal across target face
     * Z = vertical across target face
     * Y = target depth / normal
     */
    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Scoring"
    )
    int32 CalculateScore(
        const FVector& LocalImpactPoint
    ) const;


    /**
     * Returns radial distance from the center
     * of the target face.
     */
    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Scoring"
    )
    float CalculateRadialDistance(
        const FVector& LocalImpactPoint
    ) const;


public:

    // =========================================================
    // INNER / BULLSEYE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings",
        meta = (ClampMin = "0.1")
    )
    float BullseyeRadius = 5.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings"
    )
    int32 BullseyeScore = 10;


    // =========================================================
    // RING 2
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings",
        meta = (ClampMin = "0.1")
    )
    float Ring2Radius = 10.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings"
    )
    int32 Ring2Score = 8;


    // =========================================================
    // RING 3
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings",
        meta = (ClampMin = "0.1")
    )
    float Ring3Radius = 15.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings"
    )
    int32 Ring3Score = 6;


    // =========================================================
    // RING 4
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings",
        meta = (ClampMin = "0.1")
    )
    float Ring4Radius = 20.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings"
    )
    int32 Ring4Score = 4;


    // =========================================================
    // OUTER RING
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings",
        meta = (ClampMin = "0.1")
    )
    float OuterRadius = 25.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoring|Rings"
    )
    int32 OuterScore = 2;
};