#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryCelebrationVFX.generated.h"


class USceneComponent;
class UInstancedStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class UMaterialInstanceDynamic;


// =============================================================
// CELEBRATION TYPE
// =============================================================

UENUM(BlueprintType)
enum class EArcheryCelebrationType : uint8
{
    RoundComplete
        UMETA(DisplayName = "Round Complete"),

    GameComplete
        UMETA(DisplayName = "Game Complete")
};


// =============================================================
// CONFETTI RUNTIME DATA
// =============================================================

USTRUCT()
struct FArcheryConfettiParticle
{
    GENERATED_BODY()


    FVector Position =
        FVector::ZeroVector;


    FVector Velocity =
        FVector::ZeroVector;


    FVector AngularVelocity =
        FVector::ZeroVector;


    FRotator Rotation =
        FRotator::ZeroRotator;


    FVector StartScale =
        FVector::OneVector;


    float Delay =
        0.0f;


    float LifetimeScale =
        1.0f;
};


// =============================================================
// CELEBRATION VFX
// =============================================================

UCLASS()
class VRARCHERY_API AArcheryCelebrationVFX : public AActor
{
    GENERATED_BODY()


public:

    AArcheryCelebrationVFX();


    virtual void Tick(
        float DeltaTime
    ) override;


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // COMPONENTS
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Celebration|Components"
    )
    TObjectPtr<USceneComponent> Root;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Celebration|Components"
    )
    TObjectPtr<UInstancedStaticMeshComponent> ConfettiInstances;


    // =========================================================
    // MATERIAL
    // =========================================================

    /*
     * M_ArcheryCelebration must contain:
     *
     * Vector Parameter:
     *
     * TintColor
     *
     * connected to:
     *
     * Emissive Color
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Material"
    )
    FName TintParameterName =
        TEXT("TintColor");


    // =========================================================
    // ROUND COMPLETE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete",
        meta = (
            ClampMin = "4",
            ClampMax = "32"
        )
    )
    int32 RoundConfettiCount =
        14;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete",
        meta = (
            ClampMin = "0.2",
            ClampMax = "3.0"
        )
    )
    float RoundLifetime =
        1.25f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    FVector2D RoundSpeedRange =
        FVector2D(
            65.0f,
            115.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    FVector2D RoundWidthRange =
        FVector2D(
            2.0f,
            5.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    FVector2D RoundLengthRange =
        FVector2D(
            6.0f,
            12.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    float RoundSpawnWidth =
        100.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    float RoundSpawnHeight =
        70.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Round Complete"
    )
    FLinearColor RoundColor =
        FLinearColor(
            1.0f,
            0.25f,
            0.02f,
            1.0f
        );


    // =========================================================
    // GAME COMPLETE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete",
        meta = (
            ClampMin = "8",
            ClampMax = "48"
        )
    )
    int32 GameConfettiCount =
        26;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete",
        meta = (
            ClampMin = "0.3",
            ClampMax = "4.0"
        )
    )
    float GameLifetime =
        2.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    FVector2D GameSpeedRange =
        FVector2D(
            80.0f,
            145.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    FVector2D GameWidthRange =
        FVector2D(
            2.5f,
            6.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    FVector2D GameLengthRange =
        FVector2D(
            8.0f,
            16.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    float GameSpawnWidth =
        160.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    float GameSpawnHeight =
        110.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Game Complete"
    )
    FLinearColor GameColor =
        FLinearColor(
            1.0f,
            0.65f,
            0.02f,
            1.0f
        );


    // =========================================================
    // MOVEMENT
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement",
        meta = (
            ClampMin = "0.0"
        )
    )
    float GravityStrength =
        115.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement",
        meta = (
            ClampMin = "0.0",
            ClampMax = "10.0"
        )
    )
    float DragStrength =
        1.25f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement"
    )
    float UpwardVelocityBias =
        0.65f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement"
    )
    float ForwardVelocityBias =
        0.10f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement",
        meta = (
            ClampMin = "100.0"
        )
    )
    float MinimumDistanceFromCamera =
        160.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Movement",
        meta = (
            ClampMin = "0.0",
            ClampMax = "1.0"
        )
    )
    float MaximumSpawnDelay =
        0.18f;


    // =========================================================
    // INITIALIZE
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Celebration"
    )
    void InitializeCelebration(
        UMaterialInterface* InMaterial,
        EArcheryCelebrationType InCelebrationType
    );


private:

    // =========================================================
    // ASSETS
    // =========================================================

    UPROPERTY()
    TObjectPtr<UStaticMesh> ConfettiMesh;


    UPROPERTY()
    TObjectPtr<UMaterialInterface> CelebrationMaterial;


    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial;


    // =========================================================
    // PARTICLES
    // =========================================================

    UPROPERTY()
    TArray<FArcheryConfettiParticle> Particles;


    EArcheryCelebrationType CelebrationType =
        EArcheryCelebrationType::RoundComplete;


    float CurrentAge =
        0.0f;


    float CurrentLifetime =
        1.0f;


    bool bInitialized =
        false;


private:

    // =========================================================
    // MATERIAL
    // =========================================================

    bool ApplyCelebrationMaterial();


    // =========================================================
    // CONFETTI
    // =========================================================

    void CreateConfetti();


    void UpdateConfetti(
        float DeltaTime
    );


    FVector GenerateVelocity(
        const FVector& CameraForward,
        const FVector& CameraRight,
        const FVector& CameraUp,
        float Speed
    ) const;


    FVector GenerateSpawnPosition(
        const FVector& CameraLocation,
        const FVector& CameraForward,
        const FVector& CameraRight,
        const FVector& CameraUp,
        float Width,
        float Height
    ) const;


    FVector GenerateConfettiScale(
        float Width,
        float Length
    ) const;


    float CalculateShrinkScale(
        float NormalizedAge
    ) const;


    void DestroyEffect();
};