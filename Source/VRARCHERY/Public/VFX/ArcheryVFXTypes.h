#pragma once

#include "CoreMinimal.h"

#include "ArcheryVFXTypes.generated.h"


class UNiagaraSystem;


// =============================================================
// VFX QUALITY
// =============================================================

UENUM(BlueprintType)
enum class EArcheryVFXQuality : uint8
{
    Low
        UMETA(DisplayName = "Low"),

    Medium
        UMETA(DisplayName = "Medium"),

    High
        UMETA(DisplayName = "High")
};


// =============================================================
// EFFECT SETTINGS
// =============================================================

USTRUCT(BlueprintType)
struct FArcheryVFXSettings
{
    GENERATED_BODY()


public:

    // =========================================================
    // ENABLED
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX"
    )
    bool bEnabled = true;


    // =========================================================
    // NIAGARA SYSTEM
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX"
    )
    TObjectPtr<UNiagaraSystem> NiagaraSystem = nullptr;


    // =========================================================
    // PARTICLE SETTINGS
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters",
        meta = (
            ClampMin = "0",
            UIMin = "0",
            UIMax = "200"
        )
    )
    int32 SpawnCount = 10;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters",
        meta = (
            ClampMin = "0.01",
            UIMin = "0.01",
            UIMax = "10.0"
        )
    )
    float Lifetime = 0.35f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters"
    )
    FVector Velocity =
        FVector(
            100.0f,
            0.0f,
            0.0f
        );


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters",
        meta = (
            ClampMin = "0.01",
            UIMin = "0.01",
            UIMax = "10.0"
        )
    )
    float Scale = 1.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters",
        meta = (
            ClampMin = "0.0",
            UIMin = "0.0",
            UIMax = "10.0"
        )
    )
    float Intensity = 1.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters"
    )
    FLinearColor Color =
        FLinearColor::White;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Parameters"
    )
    FVector Direction =
        FVector::ForwardVector;


    // =========================================================
    // PLATFORM QUALITY
    // =========================================================

    /*
     * Low-quality multiplier.
     *
     * Example:
     *
     * SpawnCount = 20
     * LowSpawnMultiplier = 0.5
     *
     * Low quality actually spawns 10.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Quality",
        meta = (
            ClampMin = "0.0",
            UIMin = "0.0",
            UIMax = "1.0"
        )
    )
    float LowSpawnMultiplier = 0.5f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Quality",
        meta = (
            ClampMin = "0.0",
            UIMin = "0.0",
            UIMax = "1.0"
        )
    )
    float MediumSpawnMultiplier = 0.75f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Quality",
        meta = (
            ClampMin = "0.0",
            UIMin = "0.0",
            UIMax = "1.0"
        )
    )
    float HighSpawnMultiplier = 1.0f;


    // =========================================================
    // VR OPTIMIZATION
    // =========================================================

    /*
     * Recommended TRUE.
     *
     * The Niagara component is returned to the pool after
     * completion rather than constantly allocating new
     * components.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "VFX|Optimization"
    )
    bool bUsePooling = true;
};