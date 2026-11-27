#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryImpactVFX.generated.h"


class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;


// =============================================================
// SINGLE DUST SPRITE RUNTIME DATA
// =============================================================

USTRUCT()
struct FArcheryDustSprite
{
    GENERATED_BODY()


    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> MeshComponent = nullptr;


    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial = nullptr;


    FVector Velocity = FVector::ZeroVector;

    float StartSize = 3.0f;

    float EndSize = 10.0f;

    float RotationSpeed = 0.0f;

    float RotationAngle = 0.0f;
};


// =============================================================
// C++ ARCHERY IMPACT DUST EFFECT
// =============================================================

UCLASS()
class VRARCHERY_API AArcheryImpactVFX : public AActor
{
    GENERATED_BODY()


public:

    AArcheryImpactVFX();


    virtual void Tick(
        float DeltaTime
    ) override;


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // COMPONENT
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Impact VFX"
    )
    TObjectPtr<USceneComponent> Root;


    // =========================================================
    // EFFECT SETTINGS
    // =========================================================

    /*
     * Total duration of the dust puff.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX",
        meta = (
            ClampMin = "0.1",
            UIMin = "0.1",
            UIMax = "2.0"
        )
    )
    float EffectLifetime = 0.65f;


    /*
     * Keep this low for VR.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX",
        meta = (
            ClampMin = "1",
            UIMin = "1",
            UIMax = "20"
        )
    )
    int32 DustSpriteCount = 7;


    /*
     * Initial sprite size in centimeters.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Size",
        meta = (
            ClampMin = "0.1"
        )
    )
    FVector2D InitialSizeRange =
        FVector2D(
            2.5f,
            4.5f
        );


    /*
     * Final sprite size in centimeters.
     *
     * Dust expands while fading.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Size",
        meta = (
            ClampMin = "0.1"
        )
    )
    FVector2D FinalSizeRange =
        FVector2D(
            8.0f,
            14.0f
        );


    // =========================================================
    // MOVEMENT
    // =========================================================

    /*
     * Initial outward speed in cm/s.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Movement"
    )
    FVector2D SpeedRange =
        FVector2D(
            12.0f,
            28.0f
        );


    /*
     * Random sideways spread.
     *
     * Higher = wider dust puff.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Movement",
        meta = (
            ClampMin = "0.0",
            ClampMax = "1.0"
        )
    )
    float DirectionSpread = 0.55f;


    /*
     * Velocity damping.
     *
     * Higher values make the dust stop faster.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Movement",
        meta = (
            ClampMin = "0.0"
        )
    )
    float DragStrength = 5.5f;


    /*
     * Small upward drift makes dust look less mechanical.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Movement"
    )
    float UpwardDrift = 5.0f;


    // =========================================================
    // APPEARANCE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Appearance"
    )
    FLinearColor DustColor =
        FLinearColor(
            0.45f,
            0.34f,
            0.23f,
            1.0f
        );


    /*
     * Maximum opacity reached shortly after spawning.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Appearance",
        meta = (
            ClampMin = "0.0",
            ClampMax = "1.0"
        )
    )
    float MaximumOpacity = 0.55f;


    /*
     * Material parameter names.
     *
     * Your material should contain:
     *
     * Scalar Parameter: Opacity
     * Vector Parameter: TintColor
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Material"
    )
    FName OpacityParameterName =
        TEXT("Opacity");


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Impact VFX|Material"
    )
    FName TintParameterName =
        TEXT("TintColor");


    // =========================================================
    // INITIALIZATION
    // =========================================================

    /*
     * Call immediately after spawning the actor.
     *
     * ImpactNormal should point away from the target surface.
     */
    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Impact VFX"
    )
    void InitializeImpact(
        UMaterialInterface* InDustMaterial,
        const FVector& ImpactNormal
    );


private:

    // =========================================================
    // ASSETS
    // =========================================================

    UPROPERTY()
    TObjectPtr<UStaticMesh> PlaneMesh;


    UPROPERTY()
    TObjectPtr<UMaterialInterface> DustMaterial;


    // =========================================================
    // RUNTIME
    // =========================================================

    UPROPERTY()
    TArray<FArcheryDustSprite> DustSprites;


    FVector SurfaceNormal =
        FVector::ForwardVector;


    float CurrentAge = 0.0f;

    bool bInitialized = false;


private:

    void CreateDustSprites();

    FVector GenerateDustDirection() const;

    void UpdateDustSprites(
        float DeltaTime
    );

    float CalculateOpacity(
        float NormalizedAge
    ) const;

    void FaceSpriteTowardPlayer(
        FArcheryDustSprite& Sprite
    );
};