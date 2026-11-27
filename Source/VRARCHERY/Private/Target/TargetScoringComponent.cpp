#include "Target/TargetScoringComponent.h"


UTargetScoringComponent::UTargetScoringComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


// =============================================================
// RADIAL DISTANCE
// =============================================================

float UTargetScoringComponent::CalculateRadialDistance(
    const FVector& LocalImpactPoint
) const
{
    /*
     * Target face lies in local X/Z.
     *
     * Local Y is depth, therefore Y is ignored.
     */
    return
        FVector2D(
            LocalImpactPoint.X,
            LocalImpactPoint.Z
        ).Size();
}


// =============================================================
// SCORE
// =============================================================

int32 UTargetScoringComponent::CalculateScore(
    const FVector& LocalImpactPoint
) const
{
    const float Radius =
        CalculateRadialDistance(
            LocalImpactPoint
        );


    // =========================================================
    // BULLSEYE
    // =========================================================

    if (Radius <= BullseyeRadius)
    {
        return BullseyeScore;
    }


    // =========================================================
    // SECOND RING
    // =========================================================

    if (Radius <= Ring2Radius)
    {
        return Ring2Score;
    }


    // =========================================================
    // THIRD RING
    // =========================================================

    if (Radius <= Ring3Radius)
    {
        return Ring3Score;
    }


    // =========================================================
    // FOURTH RING
    // =========================================================

    if (Radius <= Ring4Radius)
    {
        return Ring4Score;
    }


    // =========================================================
    // OUTER RING
    // =========================================================

    if (Radius <= OuterRadius)
    {
        return OuterScore;
    }


    // =========================================================
    // MISS
    // =========================================================

    return 0;
}