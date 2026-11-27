#include "Bow/BowDrawComponent.h"


UBowDrawComponent::UBowDrawComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


float UBowDrawComponent::CalculateDrawAlpha(
    const FTransform& BowTransform,
    const FVector& RestWorldLocation,
    const FVector& PullWorldLocation,
    FVector& OutClampedWorldLocation
) const
{
    /*
     * Convert the bow's local draw axis
     * into world space.
     *
     * For the current bow:
     *
     * Local +Y = string pull direction.
     */
    FVector DrawAxisWorld =
        BowTransform.TransformVectorNoScale(
            LocalDrawAxis
        );


    DrawAxisWorld =
        DrawAxisWorld.GetSafeNormal();


    /*
     * Protection against an invalid
     * or zero draw axis.
     */
    if (DrawAxisWorld.IsNearlyZero())
    {
        OutClampedWorldLocation =
            RestWorldLocation;

        return 0.0f;
    }


    /*
     * Vector from the string's rest position
     * to the controller / string handle position.
     */
    const FVector PullVector =
        PullWorldLocation
        -
        RestWorldLocation;


    /*
     * Project the controller movement onto
     * the valid string-pull direction.
     *
     * Pulling in +Y produces a positive value.
     *
     * Pushing in the opposite direction produces
     * a negative value, which is then clamped to 0.
     */
    float DrawDistance =
        FVector::DotProduct(
            PullVector,
            DrawAxisWorld
        );


    /*
     * Prevent:
     *
     * - pushing the string through the bow
     * - pulling farther than MaxDrawDistance
     */
    DrawDistance =
        FMath::Clamp(
            DrawDistance,
            0.0f,
            MaxDrawDistance
        );


    /*
     * Calculate where the string is allowed
     * to physically move.
     *
     * This keeps it constrained to the
     * bow's draw axis.
     */
    OutClampedWorldLocation =
        RestWorldLocation
        +
        DrawAxisWorld
        *
        DrawDistance;


    /*
     * Prevent divide-by-zero.
     */
    if (MaxDrawDistance <= KINDA_SMALL_NUMBER)
    {
        return 0.0f;
    }


    /*
     * Convert physical draw distance
     * into normalized 0-1 DrawAlpha.
     */
    const float DrawAlpha =
        DrawDistance
        /
        MaxDrawDistance;


    return FMath::Clamp(
        DrawAlpha,
        0.0f,
        1.0f
    );
}