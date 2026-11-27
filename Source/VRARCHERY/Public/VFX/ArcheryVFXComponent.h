#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "VFX/ArcheryVFXTypes.h"

#include "ArcheryVFXComponent.generated.h"


class UNiagaraComponent;


// =============================================================
// VFX COMPONENT
// =============================================================

UCLASS(
    ClassGroup = (Archery),
    meta = (BlueprintSpawnableComponent)
)
class VRARCHERY_API UArcheryVFXComponent : public UActorComponent
{
    GENERATED_BODY()


public:

    UArcheryVFXComponent();


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // GLOBAL SETTINGS
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX"
    )
    bool bEnableVFX = true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX"
    )
    EArcheryVFXQuality VFXQuality =
        EArcheryVFXQuality::High;


    // =========================================================
    // EFFECT PRESETS
    // =========================================================

    /*
     * Normal arrow hitting target.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX|Effects"
    )
    FArcheryVFXSettings ImpactEffect;


    /*
     * Bullseye / 10-point hit.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX|Effects"
    )
    FArcheryVFXSettings BullseyeEffect;


    /*
     * Round 1 / 2 / 3 / 4 / 5 completion.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX|Effects"
    )
    FArcheryVFXSettings RoundCompleteEffect;


    /*
     * Final completion after all rounds.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX|Effects"
    )
    FArcheryVFXSettings GameCompleteEffect;


    /*
     * Optional arrow trail.
     *
     * We will integrate this later.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|VFX|Effects"
    )
    FArcheryVFXSettings ArrowTrailEffect;


    // =========================================================
    // PUBLIC EFFECT FUNCTIONS
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    UNiagaraComponent* PlayImpact(
        const FVector& WorldLocation,
        const FVector& ImpactNormal
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    UNiagaraComponent* PlayBullseye(
        const FVector& WorldLocation,
        const FVector& ImpactNormal
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    UNiagaraComponent* PlayRoundComplete(
        const FVector& WorldLocation,
        const FRotator& WorldRotation
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    UNiagaraComponent* PlayGameComplete(
        const FVector& WorldLocation,
        const FRotator& WorldRotation
    );


    // =========================================================
    // GENERIC SPAWN
    // =========================================================

    /*
     * This is the central Niagara spawn function.
     *
     * Gameplay classes should normally call:
     *
     * PlayImpact
     * PlayBullseye
     * PlayRoundComplete
     * PlayGameComplete
     *
     * rather than calling this directly.
     */
    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    UNiagaraComponent* SpawnEffect(
        const FArcheryVFXSettings& Settings,
        const FVector& WorldLocation,
        const FRotator& WorldRotation,
        const FVector& Direction
    );


    // =========================================================
    // QUALITY
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|VFX"
    )
    void SetVFXQuality(
        EArcheryVFXQuality NewQuality
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|VFX"
    )
    EArcheryVFXQuality GetVFXQuality() const;


private:

    // =========================================================
    // INTERNAL
    // =========================================================

    int32 CalculateSpawnCount(
        const FArcheryVFXSettings& Settings
    ) const;


    void ApplyUserParameters(
        UNiagaraComponent* NiagaraComponent,
        const FArcheryVFXSettings& Settings,
        const FVector& Direction
    ) const;
};