#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BowDrawComponent.generated.h"

UCLASS(
	ClassGroup=(Archery),
	meta=(BlueprintSpawnableComponent)
)
class VRARCHERY_API UBowDrawComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UBowDrawComponent();

	/**
	 * Maximum physical string pull distance in centimeters.
	 *
	 * DrawAlpha becomes 1.0 when the pull reaches this distance.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category="Archery|Bow Draw",
		meta=(ClampMin="10.0", ClampMax="100.0")
	)
	float MaxDrawDistance = 60.0f;


	/**
	 * Local direction in which the string is considered
	 * to be pulled.
	 *
	 * IMPORTANT:
	 * For this bow asset, pulling the string correctly
	 * corresponds to local +Y.
	 */
	UPROPERTY(
		EditAnywhere,
		BlueprintReadWrite,
		Category="Archery|Bow Draw"
	)
	FVector LocalDrawAxis =
		FVector(0.0f, 1.0f, 0.0f);


	/**
	 * Calculates normalized bow draw amount.
	 *
	 * 0.0 = string at rest
	 * 1.0 = maximum draw
	 *
	 * The pull is projected onto LocalDrawAxis
	 * using a dot product.
	 */
	UFUNCTION(
		BlueprintCallable,
		Category="Archery|Bow Draw"
	)
	float CalculateDrawAlpha(
		const FTransform& BowTransform,
		const FVector& RestWorldLocation,
		const FVector& PullWorldLocation,
		FVector& OutClampedWorldLocation
	) const;
};