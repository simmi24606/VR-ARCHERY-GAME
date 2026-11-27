#include "VFX/ArcheryVFXComponent.h"

#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

UArcheryVFXComponent::UArcheryVFXComponent()
{
    PrimaryComponentTick.bCanEverTick =
        false;


    // =========================================================
    // IMPACT DEFAULTS
    // =========================================================

    ImpactEffect.SpawnCount =
        10;


    ImpactEffect.Lifetime =
        0.35f;


    ImpactEffect.Velocity =
        FVector(
            90.0f,
            0.0f,
            0.0f
        );


    ImpactEffect.Scale =
        1.0f;


    ImpactEffect.Intensity =
        1.0f;


    ImpactEffect.Direction =
        FVector::ForwardVector;


    // =========================================================
    // BULLSEYE DEFAULTS
    // =========================================================

    BullseyeEffect.SpawnCount =
        20;


    BullseyeEffect.Lifetime =
        0.55f;


    BullseyeEffect.Velocity =
        FVector(
            120.0f,
            0.0f,
            0.0f
        );


    BullseyeEffect.Scale =
        1.0f;


    BullseyeEffect.Intensity =
        1.25f;


    // =========================================================
    // ROUND COMPLETE DEFAULTS
    // =========================================================

    RoundCompleteEffect.SpawnCount =
        26;


    RoundCompleteEffect.Lifetime =
        0.8f;


    RoundCompleteEffect.Velocity =
        FVector(
            0.0f,
            0.0f,
            100.0f
        );


    RoundCompleteEffect.Scale =
        1.0f;


    RoundCompleteEffect.Intensity =
        1.0f;


    RoundCompleteEffect.Direction =
        FVector::UpVector;


    // =========================================================
    // GAME COMPLETE DEFAULTS
    // =========================================================

    GameCompleteEffect.SpawnCount =
        40;


    GameCompleteEffect.Lifetime =
        1.2f;


    GameCompleteEffect.Velocity =
        FVector(
            0.0f,
            0.0f,
            130.0f
        );


    GameCompleteEffect.Scale =
        1.0f;


    GameCompleteEffect.Intensity =
        1.5f;


    GameCompleteEffect.Direction =
        FVector::UpVector;


    // =========================================================
    // ARROW TRAIL DEFAULTS
    // =========================================================

    ArrowTrailEffect.SpawnCount =
        4;


    ArrowTrailEffect.Lifetime =
        0.15f;


    ArrowTrailEffect.Velocity =
        FVector::ZeroVector;


    ArrowTrailEffect.Scale =
        0.5f;


    ArrowTrailEffect.Intensity =
        0.5f;
}


// =============================================================
// BEGIN PLAY
// =============================================================

void UArcheryVFXComponent::BeginPlay()
{
    Super::BeginPlay();
}


// =============================================================
// IMPACT
// =============================================================

UNiagaraComponent*
UArcheryVFXComponent::PlayImpact(
    const FVector& WorldLocation,
    const FVector& ImpactNormal
)
{
    const FVector SafeNormal =
        ImpactNormal.GetSafeNormal();


    const FRotator Rotation =
        SafeNormal.IsNearlyZero()
        ?
        FRotator::ZeroRotator
        :
        SafeNormal.Rotation();


    return SpawnEffect(
        ImpactEffect,
        WorldLocation,
        Rotation,
        SafeNormal
    );
}


// =============================================================
// BULLSEYE
// =============================================================

UNiagaraComponent*
UArcheryVFXComponent::PlayBullseye(
    const FVector& WorldLocation,
    const FVector& ImpactNormal
)
{
    const FVector SafeNormal =
        ImpactNormal.GetSafeNormal();


    const FRotator Rotation =
        SafeNormal.IsNearlyZero()
        ?
        FRotator::ZeroRotator
        :
        SafeNormal.Rotation();


    return SpawnEffect(
        BullseyeEffect,
        WorldLocation,
        Rotation,
        SafeNormal
    );
}


// =============================================================
// ROUND COMPLETE
// =============================================================

UNiagaraComponent*
UArcheryVFXComponent::PlayRoundComplete(
    const FVector& WorldLocation,
    const FRotator& WorldRotation
)
{
    return SpawnEffect(
        RoundCompleteEffect,
        WorldLocation,
        WorldRotation,
        FVector::UpVector
    );
}


// =============================================================
// GAME COMPLETE
// =============================================================

UNiagaraComponent*
UArcheryVFXComponent::PlayGameComplete(
    const FVector& WorldLocation,
    const FRotator& WorldRotation
)
{
    return SpawnEffect(
        GameCompleteEffect,
        WorldLocation,
        WorldRotation,
        FVector::UpVector
    );
}


// =============================================================
// GENERIC SPAWN
// =============================================================

UNiagaraComponent*
UArcheryVFXComponent::SpawnEffect(
    const FArcheryVFXSettings& Settings,
    const FVector& WorldLocation,
    const FRotator& WorldRotation,
    const FVector& Direction
)
{
    // =========================================================
    // GLOBAL DISABLE
    // =========================================================

    if (!bEnableVFX)
    {
        return nullptr;
    }


    // =========================================================
    // EFFECT DISABLE
    // =========================================================

    if (!Settings.bEnabled)
    {
        return nullptr;
    }


    // =========================================================
    // SYSTEM ASSIGNED?
    // =========================================================

    if (!IsValid(Settings.NiagaraSystem))
    {
        return nullptr;
    }


    // =========================================================
    // SPAWN WITHOUT AUTO-ACTIVATION
    // =========================================================

    /*
     * IMPORTANT:
     *
     * bAutoActivate = false.
     *
     * This allows us to configure the Niagara User Parameters
     * BEFORE an instantaneous burst is activated.
     */

    const ENCPoolMethod PoolMethod =
        Settings.bUsePooling
        ?
        ENCPoolMethod::AutoRelease
        :
        ENCPoolMethod::None;


    UNiagaraComponent* NiagaraComponent =
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            this,
            Settings.NiagaraSystem,
            WorldLocation,
            WorldRotation,
            FVector::OneVector,
            false,
            true,
            PoolMethod,
            true
        );


    if (!IsValid(NiagaraComponent))
    {
        return nullptr;
    }


    // =========================================================
    // USER PARAMETERS
    // =========================================================

    ApplyUserParameters(
        NiagaraComponent,
        Settings,
        Direction
    );


    // =========================================================
    // ACTIVATE
    // =========================================================

    NiagaraComponent->Activate(
        true
    );


    return NiagaraComponent;
}


// =============================================================
// APPLY USER PARAMETERS
// =============================================================

void UArcheryVFXComponent::ApplyUserParameters(
    UNiagaraComponent* NiagaraComponent,
    const FArcheryVFXSettings& Settings,
    const FVector& Direction
) const
{
    if (!IsValid(NiagaraComponent))
    {
        return;
    }


    const int32 FinalSpawnCount =
        CalculateSpawnCount(
            Settings
        );


    // =========================================================
    // SPAWN COUNT
    // =========================================================

    NiagaraComponent->SetVariableInt(
        TEXT("User.SpawnCount"),
        FinalSpawnCount
    );


    // =========================================================
    // LIFETIME
    // =========================================================

    NiagaraComponent->SetVariableFloat(
        TEXT("User.Lifetime"),
        Settings.Lifetime
    );


    // =========================================================
    // VELOCITY
    // =========================================================

    NiagaraComponent->SetVariableVec3(
        TEXT("User.Velocity"),
        Settings.Velocity
    );


    // =========================================================
    // SCALE
    // =========================================================

    NiagaraComponent->SetVariableFloat(
        TEXT("User.Scale"),
        Settings.Scale
    );


    // =========================================================
    // INTENSITY
    // =========================================================

    NiagaraComponent->SetVariableFloat(
        TEXT("User.Intensity"),
        Settings.Intensity
    );


    // =========================================================
    // COLOR
    // =========================================================

    NiagaraComponent->SetVariableLinearColor(
        TEXT("User.Color"),
        Settings.Color
    );


    // =========================================================
    // DIRECTION
    // =========================================================

    FVector SafeDirection =
        Direction.GetSafeNormal();


    if (SafeDirection.IsNearlyZero())
    {
        SafeDirection =
            Settings.Direction.GetSafeNormal();
    }


    if (SafeDirection.IsNearlyZero())
    {
        SafeDirection =
            FVector::ForwardVector;
    }


    NiagaraComponent->SetVariableVec3(
        TEXT("User.Direction"),
        SafeDirection
    );
}


// =============================================================
// CALCULATE SPAWN COUNT
// =============================================================

int32 UArcheryVFXComponent::CalculateSpawnCount(
    const FArcheryVFXSettings& Settings
) const
{
    float Multiplier =
        1.0f;


    switch (VFXQuality)
    {
        case EArcheryVFXQuality::Low:
        {
            Multiplier =
                Settings.LowSpawnMultiplier;

            break;
        }


        case EArcheryVFXQuality::Medium:
        {
            Multiplier =
                Settings.MediumSpawnMultiplier;

            break;
        }


        case EArcheryVFXQuality::High:
        {
            Multiplier =
                Settings.HighSpawnMultiplier;

            break;
        }


        default:
        {
            Multiplier =
                1.0f;

            break;
        }
    }


    const int32 FinalCount =
        FMath::RoundToInt(
            static_cast<float>(
                Settings.SpawnCount
            )
            *
            FMath::Max(
                Multiplier,
                0.0f
            )
        );


    return
        FMath::Max(
            FinalCount,
            0
        );
}


// =============================================================
// SET QUALITY
// =============================================================

void UArcheryVFXComponent::SetVFXQuality(
    EArcheryVFXQuality NewQuality
)
{
    VFXQuality =
        NewQuality;
}


// =============================================================
// GET QUALITY
// =============================================================

EArcheryVFXQuality
UArcheryVFXComponent::GetVFXQuality() const
{
    return
        VFXQuality;
}