#include "Arrow/ArcheryArrow.h"

#include "Target/ArcheryTarget.h"

#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PrimitiveComponent.h"

#include "GameFramework/ProjectileMovementComponent.h"

#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "Math/RotationMatrix.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryArrow::AArcheryArrow()
{
    PrimaryActorTick.bCanEverTick = true;

    Tags.AddUnique(TEXT("ArcheryArrow"));


    // =========================================================
    // GRAB COLLISION - ROOT
    // =========================================================

    GrabCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("GrabCollision")
        );

    SetRootComponent(GrabCollision);

    GrabCollision->InitBoxExtent(
        FVector(
            2.5f,
            46.5f,
            2.5f
        )
    );

    GrabCollision->SetCollisionProfileName(
        TEXT("PhysicsActor")
    );

    GrabCollision->SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );

    GrabCollision->SetGenerateOverlapEvents(true);

    GrabCollision->SetSimulatePhysics(false);


    // =========================================================
    // ARROW MESH
    // =========================================================

    ArrowMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("ArrowMesh")
        );

    ArrowMesh->SetupAttachment(
        GrabCollision
    );

    ArrowMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    ArrowMesh->SetGenerateOverlapEvents(false);

    ArrowMesh->SetSimulatePhysics(false);


    // =========================================================
    // TIP MARKER
    // =========================================================

    TipMarker =
        CreateDefaultSubobject<USphereComponent>(
            TEXT("TipMarker")
        );

    TipMarker->SetupAttachment(
        GrabCollision
    );

    TipMarker->InitSphereRadius(
        2.0f
    );

    /*
     * Physical arrow tip is local -Y.
     */
    TipMarker->SetRelativeLocation(
        FVector(
            0.0f,
            -46.5f,
            0.0f
        )
    );

    TipMarker->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    TipMarker->SetGenerateOverlapEvents(false);

    TipMarker->SetSimulatePhysics(false);


    // =========================================================
    // ARROW NOCK / REAR
    // =========================================================

    ArrowNockPoint =
        CreateDefaultSubobject<USphereComponent>(
            TEXT("ArrowNockPoint")
        );

    ArrowNockPoint->SetupAttachment(
        GrabCollision
    );

    ArrowNockPoint->InitSphereRadius(
        2.0f
    );

    ArrowNockPoint->SetRelativeLocation(
        FVector(
            0.0f,
            46.5f,
            0.0f
        )
    );

    ArrowNockPoint->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    ArrowNockPoint->SetGenerateOverlapEvents(false);

    ArrowNockPoint->SetSimulatePhysics(false);


    // =========================================================
    // PROJECTILE
    // =========================================================

    ProjectileMovement =
        CreateDefaultSubobject<UProjectileMovementComponent>(
            TEXT("ProjectileMovement")
        );

    ProjectileMovement->SetUpdatedComponent(
        GrabCollision
    );

    ProjectileMovement->bAutoActivate = false;

    /*
     * We rotate the arrow manually because
     * its physical forward is local -Y.
     */
    ProjectileMovement->bRotationFollowsVelocity = false;

    ProjectileMovement->bShouldBounce = false;

    ProjectileMovement->ProjectileGravityScale = 1.0f;

    ProjectileMovement->bForceSubStepping = true;

    ProjectileMovement->MaxSimulationTimeStep = 0.02f;

    ProjectileMovement->MaxSimulationIterations = 8;

    ProjectileMovement->MaxSpeed = 0.0f;
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryArrow::BeginPlay()
{
    Super::BeginPlay();

    UpdateArrowLayout();

    if (IsValid(ProjectileMovement.Get()))
    {
        ProjectileMovement->SetUpdatedComponent(
            GrabCollision
        );

        ProjectileMovement->ProjectileGravityScale =
            ArrowGravityScale;

        ProjectileMovement->StopMovementImmediately();

        ProjectileMovement->Velocity =
            FVector::ZeroVector;

        ProjectileMovement->Deactivate();
    }

    ApplyStateSettings(
        EArrowState::Available
    );
}


// =============================================================
// TICK
// =============================================================

void AArcheryArrow::Tick(
    float DeltaTime
)
{
    Super::Tick(DeltaTime);

    if (
        ArrowState
        !=
        EArrowState::Flying
    )
    {
        return;
    }

    /*
     * Re-orient the physical arrow tip along
     * the current projectile velocity.
     */
    if (
        IsValid(ProjectileMovement.Get())
        &&
        !ProjectileMovement->Velocity.IsNearlyZero()
    )
    {
        AlignArrowToDirection(
            ProjectileMovement->Velocity
        );
    }

    UpdateTipSweep();
}


// =============================================================
// LAYOUT
// =============================================================

void AArcheryArrow::UpdateArrowLayout()
{
    const float SafeLength =
        FMath::Max(
            ArrowLength,
            1.0f
        );

    const float HalfLength =
        SafeLength * 0.5f;


    // =========================================================
    // GRAB COLLISION
    // =========================================================

    if (IsValid(GrabCollision.Get()))
    {
        GrabCollision->SetBoxExtent(
            FVector(
                GrabCollisionThickness,
                HalfLength,
                GrabCollisionThickness
            )
        );
    }


    // =========================================================
    // TIP
    // =========================================================

    if (IsValid(TipMarker.Get()))
    {
        TipMarker->SetSphereRadius(
            MarkerRadius
        );

        TipMarker->SetRelativeLocation(
            FVector(
                0.0f,
                -HalfLength,
                0.0f
            )
            +
            TipMarkerOffset
        );
    }


    // =========================================================
    // REAR / NOCK
    // =========================================================

    if (IsValid(ArrowNockPoint.Get()))
    {
        ArrowNockPoint->SetSphereRadius(
            MarkerRadius
        );

        ArrowNockPoint->SetRelativeLocation(
            FVector(
                0.0f,
                HalfLength,
                0.0f
            )
            +
            RearNockOffset
        );
    }
}


// =============================================================
// GETTERS
// =============================================================

EArrowState AArcheryArrow::GetArrowState() const
{
    return ArrowState;
}


bool AArcheryArrow::IsFlying() const
{
    return
        ArrowState
        ==
        EArrowState::Flying;
}


bool AArcheryArrow::IsNocked() const
{
    return
        ArrowState
        ==
        EArrowState::Nocked;
}


FVector AArcheryArrow::GetArrowNockWorldLocation() const
{
    if (!IsValid(ArrowNockPoint.Get()))
    {
        return GetActorLocation();
    }

    return
        ArrowNockPoint->GetComponentLocation();
}


FVector AArcheryArrow::GetArrowTipWorldLocation() const
{
    if (!IsValid(TipMarker.Get()))
    {
        return GetActorLocation();
    }

    return
        TipMarker->GetComponentLocation();
}


// =============================================================
// PHYSICAL ARROW FORWARD
// =============================================================

FVector AArcheryArrow::GetArrowForwardWorld() const
{
    /*
     * Physical tip is local -Y.
     *
     * Therefore arrow's physical forward direction
     * is local -Y transformed into world space.
     */
    return
        GetActorTransform()
        .TransformVectorNoScale(
            FVector(
                0.0f,
                -1.0f,
                0.0f
            )
        )
        .GetSafeNormal();
}


// =============================================================
// ALIGN ARROW TO FLIGHT DIRECTION
// =============================================================

void AArcheryArrow::AlignArrowToDirection(
    const FVector& Direction
)
{
    const FVector SafeDirection =
        Direction.GetSafeNormal();

    if (SafeDirection.IsNearlyZero())
    {
        return;
    }

    /*
     * IMPORTANT:
     *
     * Physical arrowhead = local -Y.
     *
     * FRotationMatrix::MakeFromY(Vector)
     * makes local +Y point toward Vector.
     *
     * Therefore, to make local -Y point toward
     * SafeDirection, local +Y must point toward
     * -SafeDirection.
     */
    const FRotator NewRotation =
        FRotationMatrix::MakeFromY(
            -SafeDirection
        ).Rotator();

    SetActorRotation(
        NewRotation
    );
}


// =============================================================
// STOP PROJECTILE
// =============================================================

void AArcheryArrow::StopProjectile()
{
    if (!IsValid(ProjectileMovement.Get()))
    {
        return;
    }

    ProjectileMovement->StopMovementImmediately();

    ProjectileMovement->Velocity =
        FVector::ZeroVector;

    ProjectileMovement->Deactivate();
}


// =============================================================
// STATE
// =============================================================

void AArcheryArrow::ApplyStateSettings(
    EArrowState NewState
)
{
    ArrowState = NewState;

    switch (ArrowState)
    {
        case EArrowState::Available:
        {
            StopProjectile();

            bHasRegisteredImpact = false;

            bPreviousTipValid = false;

            if (IsValid(GrabCollision.Get()))
            {
                GrabCollision->SetCollisionProfileName(
                    TEXT("PhysicsActor")
                );

                GrabCollision->SetCollisionEnabled(
                    ECollisionEnabled::QueryOnly
                );

                GrabCollision->SetGenerateOverlapEvents(
                    true
                );

                GrabCollision->SetSimulatePhysics(
                    false
                );
            }

            break;
        }


        case EArrowState::Nocked:
        {
            StopProjectile();

            if (IsValid(GrabCollision.Get()))
            {
                GrabCollision->SetCollisionEnabled(
                    ECollisionEnabled::NoCollision
                );

                GrabCollision->SetGenerateOverlapEvents(
                    false
                );
            }

            break;
        }


        case EArrowState::Flying:
        {
            bHasRegisteredImpact = false;

            if (IsValid(GrabCollision.Get()))
            {
                GrabCollision->SetCollisionEnabled(
                    ECollisionEnabled::NoCollision
                );

                GrabCollision->SetGenerateOverlapEvents(
                    false
                );
            }

            if (IsValid(TipMarker.Get()))
            {
                PreviousTipWorldLocation =
                    TipMarker->GetComponentLocation();

                bPreviousTipValid = true;
            }

            break;
        }


        case EArrowState::Embedded:
        {
            StopProjectile();

            if (IsValid(GrabCollision.Get()))
            {
                GrabCollision->SetCollisionEnabled(
                    ECollisionEnabled::NoCollision
                );

                GrabCollision->SetGenerateOverlapEvents(
                    false
                );
            }

            bPreviousTipValid = false;

            break;
        }


        default:
        {
            break;
        }
    }
}


// =============================================================
// NOCK
// =============================================================

void AArcheryArrow::NockTo(
    USceneComponent* BowNockPoint
)
{
    if (!IsValid(BowNockPoint))
    {
        return;
    }

    if (
        ArrowState
        !=
        EArrowState::Available
    )
    {
        return;
    }

    StopProjectile();

    DetachFromActor(
        FDetachmentTransformRules::KeepWorldTransform
    );


    // =========================================================
    // ORIENTATION WHILE NOCKED
    // =========================================================

    /*
     * Keep the arrow aligned with the bow's
     * nock transform initially.
     */
    SetActorRotation(
        BowNockPoint->GetComponentRotation()
    );


    // =========================================================
    // ALIGN REAR MARKER TO BOW NOCK
    // =========================================================

    const FVector CurrentArrowRear =
        GetArrowNockWorldLocation();

    const FVector DesiredArrowRear =
        BowNockPoint->GetComponentLocation();

    const FVector Correction =
        DesiredArrowRear
        -
        CurrentArrowRear;

    SetActorLocation(
        GetActorLocation()
        +
        Correction,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );


    /*
     * Keep world transform after alignment.
     */
    AttachToComponent(
        BowNockPoint,
        FAttachmentTransformRules::KeepWorldTransform
    );

    ApplyStateSettings(
        EArrowState::Nocked
    );
}


// =============================================================
// DETACH
// =============================================================

void AArcheryArrow::DetachFromBow()
{
    DetachFromActor(
        FDetachmentTransformRules::KeepWorldTransform
    );
}


// =============================================================
// LAUNCH
// =============================================================

void AArcheryArrow::Launch(
    const FVector& Direction,
    float Speed
)
{
    if (
        ArrowState
        !=
        EArrowState::Nocked
    )
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryArrow: Launch ignored because arrow is not Nocked."
            )
        );

        return;
    }


    const FVector SafeDirection =
        Direction.GetSafeNormal();


    if (SafeDirection.IsNearlyZero())
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryArrow: Launch direction is zero."
            )
        );

        return;
    }


    Speed =
        FMath::Max(
            Speed,
            MinimumAllowedLaunchSpeed
        );


    // =========================================================
    // DETACH FROM BOW
    // =========================================================

    DetachFromBow();


    // =========================================================
    // ROTATE PHYSICAL TIP TOWARD SHOT DIRECTION
    // =========================================================

    AlignArrowToDirection(
        SafeDirection
    );


    // =========================================================
    // ENTER FLIGHT STATE
    // =========================================================

    ApplyStateSettings(
        EArrowState::Flying
    );


    if (!IsValid(ProjectileMovement.Get()))
    {
        return;
    }


    ProjectileMovement->SetUpdatedComponent(
        GrabCollision
    );


    ProjectileMovement->ProjectileGravityScale =
        ArrowGravityScale;


    /*
     * IMPORTANT:
     *
     * Do NOT negate this.
     *
     * SafeDirection is already the intended
     * WORLD firing direction calculated by the bow.
     */
    ProjectileMovement->Velocity =
        SafeDirection
        *
        Speed;


    if (IsValid(TipMarker.Get()))
    {
        PreviousTipWorldLocation =
            TipMarker->GetComponentLocation();

        bPreviousTipValid = true;
    }


    ProjectileMovement->Activate(
        true
    );


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryArrow FIRE | "
            "Direction=(%.3f %.3f %.3f) | "
            "Speed=%.1f | "
            "ArrowForward=(%.3f %.3f %.3f)"
        ),
        SafeDirection.X,
        SafeDirection.Y,
        SafeDirection.Z,
        Speed,
        GetArrowForwardWorld().X,
        GetArrowForwardWorld().Y,
        GetArrowForwardWorld().Z
    );
}


// =============================================================
// TIP SWEEP
// =============================================================

void AArcheryArrow::UpdateTipSweep()
{
    if (
        ArrowState
        !=
        EArrowState::Flying
        ||
        bHasRegisteredImpact
        ||
        !IsValid(TipMarker.Get())
    )
    {
        return;
    }


    const FVector CurrentTip =
        TipMarker->GetComponentLocation();


    if (!bPreviousTipValid)
    {
        PreviousTipWorldLocation =
            CurrentTip;

        bPreviousTipValid =
            true;

        return;
    }


    if (
        FVector::DistSquared(
            PreviousTipWorldLocation,
            CurrentTip
        )
        <=
        KINDA_SMALL_NUMBER
    )
    {
        return;
    }


    FHitResult Hit;


    const bool bHit =
        PerformTipSweep(
            PreviousTipWorldLocation,
            CurrentTip,
            Hit
        );


    if (bDrawTipSweepDebug)
    {
        if (UWorld* World = GetWorld())
        {
            DrawDebugLine(
                World,
                PreviousTipWorldLocation,
                CurrentTip,
                bHit
                    ? FColor::Red
                    : FColor::Green,
                false,
                1.0f,
                0,
                2.0f
            );


            DrawDebugSphere(
                World,
                CurrentTip,
                TipSweepRadius,
                12,
                FColor::Yellow,
                false,
                1.0f
            );
        }
    }


    if (bHit)
    {
        ProcessArrowImpact(
            Hit
        );

        return;
    }


    PreviousTipWorldLocation =
        CurrentTip;
}


// =============================================================
// SWEEP
// =============================================================

bool AArcheryArrow::PerformTipSweep(
    const FVector& Start,
    const FVector& End,
    FHitResult& OutHit
) const
{
    UWorld* World =
        GetWorld();


    if (!World)
    {
        return false;
    }


    FCollisionQueryParams Params(
        SCENE_QUERY_STAT(ArcheryArrowTipSweep),
        false,
        this
    );


    Params.AddIgnoredActor(
        this
    );


    Params.bTraceComplex =
        false;


    return
        World->SweepSingleByChannel(
            OutHit,
            Start,
            End,
            FQuat::Identity,
            TipTraceChannel,
            FCollisionShape::MakeSphere(
                TipSweepRadius
            ),
            Params
        );
}


// =============================================================
// IMPACT
// =============================================================

void AArcheryArrow::ProcessArrowImpact(
    const FHitResult& Hit
)
{
    if (
        ArrowState
        !=
        EArrowState::Flying
        ||
        bHasRegisteredImpact
    )
    {
        return;
    }


    AActor* HitActor =
        Hit.GetActor();


    UPrimitiveComponent* HitComponent =
        Hit.GetComponent();


    if (
        !IsValid(HitActor)
        ||
        !IsValid(HitComponent)
        ||
        HitActor == this
    )
    {
        return;
    }


    bHasRegisteredImpact =
        true;


    StopProjectile();


    if (
        AArcheryTarget* Target =
            Cast<AArcheryTarget>(
                HitActor
            )
    )
    {
        const int32 Score =
            Target->RegisterArrowHit(
                this,
                Hit
            );


        UE_LOG(
            LogTemp,
            Log,
            TEXT(
                "ArcheryArrow Target Hit | Score=%d"
            ),
            Score
        );
    }


    if (bEmbedOnImpact)
    {
        EmbedArrow(
            HitComponent,
            Hit
        );
    }


    ApplyStateSettings(
        EArrowState::Embedded
    );
}


// =============================================================
// EMBED
// =============================================================

void AArcheryArrow::EmbedArrow(
    UPrimitiveComponent* HitComponent,
    const FHitResult& Hit
)
{
    if (
        !IsValid(HitComponent)
        ||
        !IsValid(TipMarker.Get())
    )
    {
        return;
    }


    const FVector Forward =
        GetArrowForwardWorld();


    if (Forward.IsNearlyZero())
    {
        return;
    }


    const FVector DesiredTip =
        Hit.ImpactPoint
        +
        Forward
        *
        EmbedDepth;


    const FVector CurrentTip =
        TipMarker->GetComponentLocation();


    const FVector Correction =
        DesiredTip
        -
        CurrentTip;


    SetActorLocation(
        GetActorLocation()
        +
        Correction,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );


    AttachToComponent(
        HitComponent,
        FAttachmentTransformRules::KeepWorldTransform
    );
}


// =============================================================
// RESET
// =============================================================

void AArcheryArrow::ResetArrow()
{
    DetachFromActor(
        FDetachmentTransformRules::KeepWorldTransform
    );


    bHasRegisteredImpact =
        false;


    bPreviousTipValid =
        false;


    ApplyStateSettings(
        EArrowState::Available
    );
}