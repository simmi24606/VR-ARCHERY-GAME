#include "VFX/ArcheryCelebrationVFX.h"

#include "Camera/PlayerCameraManager.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"

#include "Engine/StaticMesh.h"

#include "Kismet/GameplayStatics.h"

#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

#include "UObject/ConstructorHelpers.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryCelebrationVFX::AArcheryCelebrationVFX()
{
    PrimaryActorTick.bCanEverTick =
        true;


    PrimaryActorTick.bStartWithTickEnabled =
        false;


    // =========================================================
    // ROOT
    // =========================================================

    Root =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("Root")
        );


    SetRootComponent(
        Root
    );


    // =========================================================
    // INSTANCED CONFETTI
    // =========================================================

    ConfettiInstances =
        CreateDefaultSubobject<UInstancedStaticMeshComponent>(
            TEXT("ConfettiInstances")
        );


    ConfettiInstances->SetupAttachment(
        Root
    );


    ConfettiInstances->SetMobility(
        EComponentMobility::Movable
    );


    ConfettiInstances->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    ConfettiInstances->SetGenerateOverlapEvents(
        false
    );


    ConfettiInstances->SetCastShadow(
        false
    );


    ConfettiInstances->SetReceivesDecals(
        false
    );


    ConfettiInstances->SetCanEverAffectNavigation(
        false
    );


    // =========================================================
    // BUILT-IN CUBE
    // =========================================================

    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        CubeFinder(
            TEXT("/Engine/BasicShapes/Cube.Cube")
        );


    if (CubeFinder.Succeeded())
    {
        ConfettiMesh =
            CubeFinder.Object;


        ConfettiInstances->SetStaticMesh(
            ConfettiMesh
        );
    }
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryCelebrationVFX::BeginPlay()
{
    Super::BeginPlay();


    SetActorTickEnabled(
        false
    );


    if (!IsValid(ConfettiMesh))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: Cube mesh is invalid."
            )
        );
    }
}


// =============================================================
// INITIALIZE
// =============================================================

void AArcheryCelebrationVFX::InitializeCelebration(
    UMaterialInterface* InMaterial,
    EArcheryCelebrationType InCelebrationType
)
{
    // =========================================================
    // VALIDATE COMPONENTS
    // =========================================================

    if (!IsValid(ConfettiInstances))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: ConfettiInstances is invalid."
            )
        );


        Destroy();

        return;
    }


    if (!IsValid(ConfettiMesh))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: ConfettiMesh is invalid."
            )
        );


        Destroy();

        return;
    }


    // =========================================================
    // VALIDATE MATERIAL
    // =========================================================

    if (!IsValid(InMaterial))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: InMaterial is NULL. "
                "Set Celebration Material in BP_ArcheryRoundManager."
            )
        );


        Destroy();

        return;
    }


    CelebrationMaterial =
        InMaterial;


    CelebrationType =
        InCelebrationType;


    CurrentAge =
        0.0f;


    // =========================================================
    // SELECT LIFETIME
    // =========================================================

    if (
        CelebrationType
        ==
        EArcheryCelebrationType::GameComplete
    )
    {
        CurrentLifetime =
            FMath::Max(
                GameLifetime,
                0.1f
            );
    }
    else
    {
        CurrentLifetime =
            FMath::Max(
                RoundLifetime,
                0.1f
            );
    }


    // =========================================================
    // CREATE + ASSIGN MATERIAL
    // =========================================================

    if (!ApplyCelebrationMaterial())
    {
        Destroy();

        return;
    }


    // =========================================================
    // CREATE CONFETTI
    // =========================================================

    CreateConfetti();


    if (Particles.IsEmpty())
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: No confetti particles created."
            )
        );


        Destroy();

        return;
    }


    /*
     * Reapply after AddInstance calls.
     *
     * Normally this should not be required, but doing it here
     * makes sure the ISM render proxy uses our MID rather than
     * an inherited/default material.
     */
    ConfettiInstances->SetMaterial(
        0,
        DynamicMaterial
    );


    ConfettiInstances->MarkRenderStateDirty();


    // =========================================================
    // DEBUG VALIDATION
    // =========================================================

    UMaterialInterface* AssignedMaterial =
        ConfettiInstances->GetMaterial(
            0
        );


    UE_LOG(
        LogTemp,
        Warning,
        TEXT(
            "ArcheryCelebrationVFX: BaseMaterial=%s | MID=%s | AssignedMaterial=%s"
        ),
        *GetNameSafe(
            CelebrationMaterial
        ),
        *GetNameSafe(
            DynamicMaterial
        ),
        *GetNameSafe(
            AssignedMaterial
        )
    );


    // =========================================================
    // START
    // =========================================================

    bInitialized =
        true;


    SetActorTickEnabled(
        true
    );
}


// =============================================================
// APPLY MATERIAL
// =============================================================

bool AArcheryCelebrationVFX::ApplyCelebrationMaterial()
{
    if (
        !IsValid(CelebrationMaterial)
        ||
        !IsValid(ConfettiInstances)
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: Cannot apply material."
            )
        );


        return false;
    }


    // =========================================================
    // SET BASE MATERIAL FIRST
    // =========================================================

    ConfettiInstances->SetMaterial(
        0,
        CelebrationMaterial
    );


    // =========================================================
    // CREATE MID
    // =========================================================

    DynamicMaterial =
        UMaterialInstanceDynamic::Create(
            CelebrationMaterial,
            this
        );


    if (!IsValid(DynamicMaterial))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryCelebrationVFX: Failed to create MID from %s."
            ),
            *GetNameSafe(
                CelebrationMaterial
            )
        );


        return false;
    }


    // =========================================================
    // ASSIGN MID
    // =========================================================

    ConfettiInstances->SetMaterial(
        0,
        DynamicMaterial
    );


    // =========================================================
    // SELECT COLOR
    // =========================================================

    const FLinearColor SelectedColor =
        CelebrationType
            ==
            EArcheryCelebrationType::GameComplete
        ?
            GameColor
        :
            RoundColor;


    // =========================================================
    // SET PARAMETER
    // =========================================================

    DynamicMaterial->SetVectorParameterValue(
        TintParameterName,
        SelectedColor
    );


    /*
     * Set it explicitly as well.
     *
     * This guarantees that a Blueprint accidentally changing
     * TintParameterName does not prevent our standard material
     * parameter from working.
     */
    if (
        TintParameterName
        !=
        TEXT("TintColor")
    )
    {
        DynamicMaterial->SetVectorParameterValue(
            TEXT("TintColor"),
            SelectedColor
        );
    }


    // =========================================================
    // FORCE RENDER UPDATE
    // =========================================================

    ConfettiInstances->MarkRenderStateDirty();


    UE_LOG(
        LogTemp,
        Warning,
        TEXT(
            "ArcheryCelebrationVFX: Applied %s with TintColor R=%.2f G=%.2f B=%.2f"
        ),
        *GetNameSafe(
            CelebrationMaterial
        ),
        SelectedColor.R,
        SelectedColor.G,
        SelectedColor.B
    );


    return true;
}


// =============================================================
// CREATE CONFETTI
// =============================================================

void AArcheryCelebrationVFX::CreateConfetti()
{
    if (!IsValid(ConfettiInstances))
    {
        return;
    }


    ConfettiInstances->ClearInstances();


    Particles.Empty();


    const bool bGameComplete =
        CelebrationType
        ==
        EArcheryCelebrationType::GameComplete;


    // =========================================================
    // SETTINGS
    // =========================================================

    int32 Count =
        bGameComplete
        ?
        GameConfettiCount
        :
        RoundConfettiCount;


    Count =
        FMath::Clamp(
            Count,
            1,
            48
        );


    const FVector2D SpeedRange =
        bGameComplete
        ?
        GameSpeedRange
        :
        RoundSpeedRange;


    const FVector2D WidthRange =
        bGameComplete
        ?
        GameWidthRange
        :
        RoundWidthRange;


    const FVector2D LengthRange =
        bGameComplete
        ?
        GameLengthRange
        :
        RoundLengthRange;


    const float SpawnWidth =
        bGameComplete
        ?
        GameSpawnWidth
        :
        RoundSpawnWidth;


    const float SpawnHeight =
        bGameComplete
        ?
        GameSpawnHeight
        :
        RoundSpawnHeight;


    // =========================================================
    // CAMERA BASIS
    // =========================================================

    FVector CameraLocation =
        GetActorLocation();


    FVector CameraForward =
        GetActorForwardVector()
        .GetSafeNormal();


    FVector CameraRight =
        GetActorRightVector()
        .GetSafeNormal();


    FVector CameraUp =
        FVector::UpVector;


    APlayerCameraManager* CameraManager =
        UGameplayStatics::GetPlayerCameraManager(
            this,
            0
        );


    if (IsValid(CameraManager))
    {
        FRotator CameraRotation;


        CameraManager->GetCameraViewPoint(
            CameraLocation,
            CameraRotation
        );


        const FRotationMatrix CameraMatrix(
            CameraRotation
        );


        CameraForward =
            CameraMatrix
            .GetUnitAxis(EAxis::X)
            .GetSafeNormal();


        CameraRight =
            CameraMatrix
            .GetUnitAxis(EAxis::Y)
            .GetSafeNormal();


        CameraUp =
            CameraMatrix
            .GetUnitAxis(EAxis::Z)
            .GetSafeNormal();
    }


    // =========================================================
    // RESERVE
    // =========================================================

    Particles.Reserve(
        Count
    );


    // =========================================================
    // CREATE INSTANCES
    // =========================================================

    for (
        int32 Index = 0;
        Index < Count;
        ++Index
    )
    {
        FArcheryConfettiParticle Particle;


        // =====================================================
        // WIDTH
        // =====================================================

        const float Width =
            FMath::FRandRange(
                FMath::Min(
                    WidthRange.X,
                    WidthRange.Y
                ),
                FMath::Max(
                    WidthRange.X,
                    WidthRange.Y
                )
            );


        // =====================================================
        // LENGTH
        // =====================================================

        const float Length =
            FMath::FRandRange(
                FMath::Min(
                    LengthRange.X,
                    LengthRange.Y
                ),
                FMath::Max(
                    LengthRange.X,
                    LengthRange.Y
                )
            );


        // =====================================================
        // SPEED
        // =====================================================

        const float Speed =
            FMath::FRandRange(
                FMath::Min(
                    SpeedRange.X,
                    SpeedRange.Y
                ),
                FMath::Max(
                    SpeedRange.X,
                    SpeedRange.Y
                )
            );


        // =====================================================
        // POSITION
        // =====================================================

        Particle.Position =
            GenerateSpawnPosition(
                CameraLocation,
                CameraForward,
                CameraRight,
                CameraUp,
                SpawnWidth,
                SpawnHeight
            );


        // =====================================================
        // VELOCITY
        // =====================================================

        Particle.Velocity =
            GenerateVelocity(
                CameraForward,
                CameraRight,
                CameraUp,
                Speed
            );


        // =====================================================
        // INITIAL ROTATION
        // =====================================================

        Particle.Rotation =
            FRotator(
                FMath::FRandRange(
                    0.0f,
                    360.0f
                ),
                FMath::FRandRange(
                    0.0f,
                    360.0f
                ),
                FMath::FRandRange(
                    0.0f,
                    360.0f
                )
            );


        // =====================================================
        // SPIN
        // =====================================================

        Particle.AngularVelocity =
            FVector(
                FMath::FRandRange(
                    -260.0f,
                    260.0f
                ),
                FMath::FRandRange(
                    -260.0f,
                    260.0f
                ),
                FMath::FRandRange(
                    -260.0f,
                    260.0f
                )
            );


        // =====================================================
        // SCALE
        // =====================================================

        Particle.StartScale =
            GenerateConfettiScale(
                Width,
                Length
            );


        // =====================================================
        // DELAY
        // =====================================================

        Particle.Delay =
            FMath::FRandRange(
                0.0f,
                FMath::Max(
                    MaximumSpawnDelay,
                    0.0f
                )
            );


        // =====================================================
        // PARTICLE LIFETIME
        // =====================================================

        Particle.LifetimeScale =
            FMath::FRandRange(
                0.85f,
                1.0f
            );


        // =====================================================
        // SAVE
        // =====================================================

        Particles.Add(
            Particle
        );


        // =====================================================
        // ADD HIDDEN INSTANCE
        // =====================================================

        ConfettiInstances->AddInstance(
            FTransform(
                Particle.Rotation,
                Particle.Position,
                FVector::ZeroVector
            ),
            true
        );
    }


    // =========================================================
    // ENSURE MATERIAL SURVIVES INSTANCE CREATION
    // =========================================================

    if (IsValid(DynamicMaterial))
    {
        ConfettiInstances->SetMaterial(
            0,
            DynamicMaterial
        );
    }


    ConfettiInstances->MarkRenderStateDirty();
}


// =============================================================
// SPAWN POSITION
// =============================================================

FVector AArcheryCelebrationVFX::GenerateSpawnPosition(
    const FVector& CameraLocation,
    const FVector& CameraForward,
    const FVector& CameraRight,
    const FVector& CameraUp,
    float Width,
    float Height
) const
{
    const float SafeDistance =
        FMath::Max(
            MinimumDistanceFromCamera,
            100.0f
        );


    FVector Center =
        GetActorLocation();


    // =========================================================
    // MAKE SURE EFFECT IS IN FRONT OF CAMERA
    // =========================================================

    const FVector ToCenter =
        Center
        -
        CameraLocation;


    const float ForwardDistance =
        FVector::DotProduct(
            ToCenter,
            CameraForward
        );


    if (ForwardDistance < SafeDistance)
    {
        Center =
            CameraLocation
            +
            CameraForward
            *
            SafeDistance;
    }


    // =========================================================
    // RECTANGULAR SCREEN-LIKE SPREAD
    // =========================================================

    const float HorizontalOffset =
        FMath::FRandRange(
            -Width * 0.5f,
            Width * 0.5f
        );


    const float VerticalOffset =
        FMath::FRandRange(
            -Height * 0.35f,
            Height * 0.65f
        );


    /*
     * Only positive depth.
     *
     * Nothing starts between the center point
     * and the player's headset.
     */
    const float DepthOffset =
        FMath::FRandRange(
            0.0f,
            35.0f
        );


    return
        Center
        +
        CameraRight
        *
        HorizontalOffset
        +
        CameraUp
        *
        VerticalOffset
        +
        CameraForward
        *
        DepthOffset;
}


// =============================================================
// VELOCITY
// =============================================================

FVector AArcheryCelebrationVFX::GenerateVelocity(
    const FVector& CameraForward,
    const FVector& CameraRight,
    const FVector& CameraUp,
    float Speed
) const
{
    const float Horizontal =
        FMath::FRandRange(
            -1.0f,
            1.0f
        );


    const float Vertical =
        FMath::FRandRange(
            0.20f,
            1.0f
        )
        +
        UpwardVelocityBias;


    /*
     * Positive forward velocity only.
     *
     * Confetti does not fly into player's face.
     */
    const float MaximumForward =
        FMath::Max(
            ForwardVelocityBias,
            0.03f
        );


    const float Forward =
        FMath::FRandRange(
            0.02f,
            MaximumForward
        );


    FVector Direction =
        CameraRight * Horizontal
        +
        CameraUp * Vertical
        +
        CameraForward * Forward;


    if (Direction.IsNearlyZero())
    {
        Direction =
            CameraUp;
    }


    return
        Direction.GetSafeNormal()
        *
        FMath::Max(
            Speed,
            0.0f
        );
}


// =============================================================
// CONFETTI SCALE
// =============================================================

FVector AArcheryCelebrationVFX::GenerateConfettiScale(
    float Width,
    float Length
) const
{
    /*
     * Engine Cube:
     *
     * approximately 100 x 100 x 100 cm.
     *
     * We flatten it heavily to make a thin strip.
     */

    constexpr float Thickness =
        0.75f;


    return
        FVector(
            FMath::Max(
                Width / 100.0f,
                0.001f
            ),

            FMath::Max(
                Thickness / 100.0f,
                0.001f
            ),

            FMath::Max(
                Length / 100.0f,
                0.001f
            )
        );
}


// =============================================================
// TICK
// =============================================================

void AArcheryCelebrationVFX::Tick(
    float DeltaTime
)
{
    Super::Tick(
        DeltaTime
    );


    if (!bInitialized)
    {
        return;
    }


    CurrentAge +=
        DeltaTime;


    if (
        CurrentAge
        >=
        CurrentLifetime
    )
    {
        DestroyEffect();

        return;
    }


    UpdateConfetti(
        DeltaTime
    );
}


// =============================================================
// UPDATE CONFETTI
// =============================================================

void AArcheryCelebrationVFX::UpdateConfetti(
    float DeltaTime
)
{
    if (
        !IsValid(ConfettiInstances)
        ||
        Particles.IsEmpty()
    )
    {
        return;
    }


    TArray<FTransform> UpdatedTransforms;


    UpdatedTransforms.Reserve(
        Particles.Num()
    );


    // =========================================================
    // GRAVITY
    // =========================================================

    const FVector Gravity =
        FVector(
            0.0f,
            0.0f,
            -FMath::Max(
                GravityStrength,
                0.0f
            )
        );


    // =========================================================
    // DRAG
    // =========================================================

    const float DragMultiplier =
        FMath::Exp(
            -FMath::Max(
                DragStrength,
                0.0f
            )
            *
            DeltaTime
        );


    // =========================================================
    // PARTICLES
    // =========================================================

    for (
        FArcheryConfettiParticle& Particle :
        Particles
    )
    {
        // =====================================================
        // WAIT FOR START DELAY
        // =====================================================

        if (CurrentAge < Particle.Delay)
        {
            UpdatedTransforms.Add(
                FTransform(
                    Particle.Rotation,
                    Particle.Position,
                    FVector::ZeroVector
                )
            );


            continue;
        }


        // =====================================================
        // AGE
        // =====================================================

        const float ParticleAge =
            CurrentAge
            -
            Particle.Delay;


        const float ParticleLifetime =
            FMath::Max(
                CurrentLifetime
                *
                Particle.LifetimeScale
                -
                Particle.Delay,
                0.05f
            );


        const float NormalizedAge =
            FMath::Clamp(
                ParticleAge
                /
                ParticleLifetime,
                0.0f,
                1.0f
            );


        // =====================================================
        // MOVEMENT
        // =====================================================

        Particle.Velocity +=
            Gravity
            *
            DeltaTime;


        Particle.Velocity *=
            DragMultiplier;


        Particle.Position +=
            Particle.Velocity
            *
            DeltaTime;


        // =====================================================
        // ROTATION
        // =====================================================

        Particle.Rotation.Pitch +=
            Particle.AngularVelocity.X
            *
            DeltaTime;


        Particle.Rotation.Yaw +=
            Particle.AngularVelocity.Y
            *
            DeltaTime;


        Particle.Rotation.Roll +=
            Particle.AngularVelocity.Z
            *
            DeltaTime;


        // =====================================================
        // SHRINK
        // =====================================================

        const float ShrinkScale =
            CalculateShrinkScale(
                NormalizedAge
            );


        const FVector CurrentScale =
            Particle.StartScale
            *
            ShrinkScale;


        // =====================================================
        // NEW TRANSFORM
        // =====================================================

        UpdatedTransforms.Add(
            FTransform(
                Particle.Rotation,
                Particle.Position,
                CurrentScale
            )
        );
    }


    // =========================================================
    // BATCH UPDATE
    // =========================================================

    if (
        UpdatedTransforms.Num()
        ==
        ConfettiInstances->GetInstanceCount()
    )
    {
        ConfettiInstances->BatchUpdateInstancesTransforms(
            0,
            UpdatedTransforms,
            true,
            true,
            true
        );
    }
}


// =============================================================
// SHRINK
// =============================================================

float AArcheryCelebrationVFX::CalculateShrinkScale(
    float NormalizedAge
) const
{
    NormalizedAge =
        FMath::Clamp(
            NormalizedAge,
            0.0f,
            1.0f
        );


    /*
     * Full size for first 75%.
     */
    constexpr float ShrinkStart =
        0.75f;


    if (NormalizedAge <= ShrinkStart)
    {
        return 1.0f;
    }


    const float ShrinkAlpha =
        FMath::Clamp(
            (NormalizedAge - ShrinkStart)
            /
            (1.0f - ShrinkStart),
            0.0f,
            1.0f
        );


    return
        FMath::Lerp(
            1.0f,
            0.0f,
            FMath::SmoothStep(
                0.0f,
                1.0f,
                ShrinkAlpha
            )
        );
}


// =============================================================
// DESTROY
// =============================================================

void AArcheryCelebrationVFX::DestroyEffect()
{
    bInitialized =
        false;


    SetActorTickEnabled(
        false
    );


    if (IsValid(ConfettiInstances))
    {
        ConfettiInstances->ClearInstances();
    }


    Particles.Empty();


    Destroy();
}