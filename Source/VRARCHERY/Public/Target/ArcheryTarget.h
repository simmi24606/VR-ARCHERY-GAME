#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryTarget.generated.h"


class USceneComponent;
class UStaticMeshComponent;
class UBoxComponent;
class UTextRenderComponent;

class USoundBase;
class UNiagaraSystem;
class UMaterialInterface;

class AArcheryArrow;
class AArcheryGameManager;
class AArcheryImpactVFX;

class UTargetScoringComponent;
class UArcheryVFXComponent;


// =============================================================
// ARCHERY TARGET
// =============================================================

UCLASS()
class VRARCHERY_API AArcheryTarget : public AActor
{
    GENERATED_BODY()


public:

    AArcheryTarget();


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // COMPONENTS
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<USceneComponent> Root;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<UStaticMeshComponent> TargetMesh;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<UBoxComponent> HitCollision;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<USceneComponent> TargetCenter;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<UTextRenderComponent> ScoreText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<UTargetScoringComponent> ScoringComponent;


    /*
     * Retained for Bullseye / future Round effects.
     *
     * Normal impact dust no longer depends on Niagara.
     */
    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Target|Components"
    )
    TObjectPtr<UArcheryVFXComponent> VFXComponent;


    // =========================================================
    // DISPLAY
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Display"
    )
    bool bShowTargetScore = false;


    // =========================================================
    // AUDIO
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Audio"
    )
    TObjectPtr<USoundBase> ImpactSound;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Audio"
    )
    TObjectPtr<USoundBase> BullseyeSound;


    // =========================================================
    // C++ IMPACT DUST
    // =========================================================

    /*
     * Assign one translucent material here.
     *
     * Required material parameters:
     *
     * Scalar:
     * Opacity
     *
     * Vector:
     * TintColor
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Impact Dust"
    )
    TObjectPtr<UMaterialInterface> ImpactDustMaterial;


    /*
     * Normally leave this as AArcheryImpactVFX.
     *
     * You can optionally use a Blueprint child later.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Impact Dust"
    )
    TSubclassOf<AArcheryImpactVFX> ImpactVFXClass;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Impact Dust"
    )
    bool bEnableCppImpactDust = true;


    // =========================================================
    // OPTIONAL LEGACY NIAGARA
    // =========================================================

    /*
     * Normal ImpactVFX is no longer used by default.
     *
     * Kept only so old Blueprint values are not lost.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Legacy VFX"
    )
    TObjectPtr<UNiagaraSystem> ImpactVFX;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Legacy VFX"
    )
    TObjectPtr<UNiagaraSystem> BullseyeVFX;


    // =========================================================
    // SCORING
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Target|Scoring",
        meta = (
            ClampMin = "1",
            UIMin = "1"
        )
    )
    int32 BullseyeScore = 10;


    // =========================================================
    // HIT
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Target"
    )
    int32 RegisterArrowHit(
        AArcheryArrow* Arrow,
        const FHitResult& HitResult
    );


    // =========================================================
    // RESET
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Target"
    )
    void ResetTarget();


    // =========================================================
    // GETTERS
    // =========================================================

    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Target"
    )
    int32 GetTargetTotalScore() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Target"
    )
    USceneComponent* GetTargetCenter() const;


private:

    UPROPERTY()
    TObjectPtr<AArcheryGameManager> GameManager;


    int32 TargetTotalScore = 0;


    UPROPERTY()
    TSet<TWeakObjectPtr<AArcheryArrow>> ScoredArrows;


private:

    void FindGameManager();


    int32 CalculateScoreFromImpact(
        const FVector& ImpactPoint
    ) const;


    void UpdateScoreText();


    void PlayHitFeedback(
        int32 Score,
        const FVector& ImpactPoint,
        const FVector& ImpactNormal
    );


    void SpawnCppImpactDust(
        const FVector& ImpactPoint,
        const FVector& ImpactNormal
    );
};