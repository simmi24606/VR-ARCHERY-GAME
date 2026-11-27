#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "BowNockComponent.generated.h"


/**
 * Collision sphere positioned around the bow's
 * nocking point.
 *
 * Its job on Day 2 is only to:
 *
 * 1. Detect an arrow entering the nock area.
 * 2. Remember that arrow as the current candidate.
 * 3. Clear the candidate when the arrow leaves.
 *
 * Actual snapping/nocking is handled by AArcheryBow.
 */
UCLASS(
    ClassGroup=(Archery),
    meta=(BlueprintSpawnableComponent)
)
class VRARCHERY_API UBowNockComponent : public USphereComponent
{
    GENERATED_BODY()


public:

    UBowNockComponent();


    /**
     * Returns the Actor currently inside
     * the nocking zone.
     *
     * nullptr means no valid arrow is available.
     */
    UFUNCTION(
        BlueprintPure,
        Category="Archery|Nocking"
    )
    AActor* GetCandidateActor() const;


    /**
     * Returns true when a valid arrow
     * is currently inside the nock zone.
     */
    UFUNCTION(
        BlueprintPure,
        Category="Archery|Nocking"
    )
    bool HasCandidate() const;


    /**
     * Explicitly clears the current candidate.
     *
     * AArcheryBow can call this after successfully
     * nocking an arrow.
     */
    UFUNCTION(
        BlueprintCallable,
        Category="Archery|Nocking"
    )
    void ClearCandidate();


protected:

    virtual void BeginPlay() override;


    /**
     * Called when an Actor/component enters
     * the NockZone sphere.
     */
    UFUNCTION()
    void HandleBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComponent,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );


    /**
     * Called when an Actor/component leaves
     * the NockZone sphere.
     */
    UFUNCTION()
    void HandleEndOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComponent,
        int32 OtherBodyIndex
    );


    /**
     * Tag used to identify arrow Actors.
     *
     * Our AArcheryArrow class will automatically
     * receive this same tag when we create it next.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Nocking"
    )
    FName RequiredArrowTag =
        TEXT("ArcheryArrow");


    /**
     * If true, only Actors carrying
     * RequiredArrowTag are accepted.
     *
     * Keep this true for normal gameplay.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Nocking"
    )
    bool bRequireArrowTag = true;


private:

    /**
     * Current possible arrow.
     *
     * Weak pointer is used because this
     * component does not own the Actor.
     */
    TWeakObjectPtr<AActor> CandidateActor;
};