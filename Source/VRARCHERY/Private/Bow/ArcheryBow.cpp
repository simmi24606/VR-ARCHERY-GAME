#include "Bow/ArcheryBow.h"

#include "Arrow/ArcheryArrow.h"
#include "Arrow/ArcheryStringHandle.h"

#include "Bow/BowAimComponent.h"
#include "Bow/BowPoseComponent.h"

#include "Game/ArcheryGameManager.h"

#include "Components/BoxComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

#include "Engine/StaticMesh.h"
#include "Engine/World.h"

#include "GameFramework/PlayerController.h"

#include "Kismet/GameplayStatics.h"

#include "Math/RotationMatrix.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

#include "Sound/SoundBase.h"

#include "UObject/ConstructorHelpers.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryBow::AArcheryBow()
{
    PrimaryActorTick.bCanEverTick = true;


    // =========================================================
    // BOW GRAB COLLISION - ROOT
    // =========================================================

    BowGrabCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("BowGrabCollision")
        );


    SetRootComponent(
        BowGrabCollision
    );


    BowGrabCollision->InitBoxExtent(
        HandleCollisionExtent
    );


    BowGrabCollision->SetCollisionProfileName(
        TEXT("PhysicsActor")
    );


    BowGrabCollision->SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );


    BowGrabCollision->SetGenerateOverlapEvents(
        true
    );


    BowGrabCollision->SetSimulatePhysics(
        false
    );


    // =========================================================
    // BOW MESH
    // =========================================================

    BowMesh =
        CreateDefaultSubobject<UPoseableMeshComponent>(
            TEXT("BowMesh")
        );


    BowMesh->SetupAttachment(
        BowGrabCollision
    );


    BowMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    BowMesh->SetGenerateOverlapEvents(
        false
    );


    BowMesh->SetSimulatePhysics(
        false
    );


    // =========================================================
    // NOCK POINT
    // =========================================================

    NockPoint =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("NockPoint")
        );


    NockPoint->SetupAttachment(
        BowGrabCollision
    );


    // =========================================================
    // ARROW REST
    // =========================================================

    ArrowRestPoint =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("ArrowRestPoint")
        );


    ArrowRestPoint->SetupAttachment(
        BowGrabCollision
    );


    // =========================================================
    // NOCK ZONE
    // =========================================================

    NockZone =
        CreateDefaultSubobject<USphereComponent>(
            TEXT("NockZone")
        );


    NockZone->SetupAttachment(
        BowGrabCollision
    );


    NockZone->InitSphereRadius(
        NockZoneRadius
    );


    NockZone->SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );


    NockZone->SetCollisionObjectType(
        ECC_WorldDynamic
    );


    NockZone->SetCollisionResponseToAllChannels(
        ECR_Ignore
    );


    NockZone->SetCollisionResponseToChannel(
        ECC_PhysicsBody,
        ECR_Overlap
    );


    NockZone->SetCollisionResponseToChannel(
        ECC_WorldDynamic,
        ECR_Overlap
    );


    NockZone->SetGenerateOverlapEvents(
        true
    );


    // =========================================================
    // BOW LOGIC COMPONENTS
    // =========================================================

    BowPose =
        CreateDefaultSubobject<UBowPoseComponent>(
            TEXT("BowPose")
        );


    BowAim =
        CreateDefaultSubobject<UBowAimComponent>(
            TEXT("BowAim")
        );


    // =========================================================
    // STRING VISUAL - TOP
    // =========================================================

    TopStringVisual =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("TopStringVisual")
        );


    TopStringVisual->SetupAttachment(
        BowGrabCollision
    );


    TopStringVisual->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    TopStringVisual->SetGenerateOverlapEvents(
        false
    );


    // =========================================================
    // STRING VISUAL - BOTTOM
    // =========================================================

    BottomStringVisual =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("BottomStringVisual")
        );


    BottomStringVisual->SetupAttachment(
        BowGrabCollision
    );


    BottomStringVisual->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    BottomStringVisual->SetGenerateOverlapEvents(
        false
    );


    // =========================================================
    // DEFAULT CYLINDER FOR STRING
    // =========================================================

    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        CylinderMeshFinder(
            TEXT("/Engine/BasicShapes/Cylinder.Cylinder")
        );


    if (CylinderMeshFinder.Succeeded())
    {
        TopStringVisual->SetStaticMesh(
            CylinderMeshFinder.Object
        );


        BottomStringVisual->SetStaticMesh(
            CylinderMeshFinder.Object
        );
    }


    // =========================================================
    // AIM MARKER
    // =========================================================

    AimMarker =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("AimMarker")
        );


    AimMarker->SetupAttachment(
        BowGrabCollision
    );


    AimMarker->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    AimMarker->SetGenerateOverlapEvents(
        false
    );


    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        SphereMeshFinder(
            TEXT("/Engine/BasicShapes/Sphere.Sphere")
        );


    if (SphereMeshFinder.Succeeded())
    {
        AimMarker->SetStaticMesh(
            SphereMeshFinder.Object
        );
    }


    AimMarker->SetRelativeScale3D(
        FVector(0.03f)
    );


    AimMarker->SetVisibility(
        false
    );


    AimMarker->SetHiddenInGame(
        true
    );
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryBow::BeginPlay()
{
    Super::BeginPlay();


    // =========================================================
    // APPLY EDITABLE COLLISION VALUES
    // =========================================================

    if (IsValid(BowGrabCollision))
    {
        BowGrabCollision->SetBoxExtent(
            HandleCollisionExtent
        );
    }


    if (IsValid(NockZone))
    {
        NockZone->SetSphereRadius(
            NockZoneRadius
        );
    }


    // =========================================================
    // FIND GAME MANAGER
    // =========================================================

    GameManager =
        Cast<AArcheryGameManager>(
            UGameplayStatics::GetActorOfClass(
                this,
                AArcheryGameManager::StaticClass()
            )
        );


    if (!IsValid(GameManager))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryBow: ArcheryGameManager not found."
            )
        );
    }


    // =========================================================
    // INITIALIZE BOW POSE
    // =========================================================

    if (
        !IsValid(BowPose)
        ||
        !IsValid(BowMesh)
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryBow: BowPose or BowMesh is invalid."
            )
        );

        return;
    }


    if (!BowPose->InitializeBow(BowMesh))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryBow: Bow pose initialization failed."
            )
        );

        return;
    }


    // =========================================================
    // SCALE-SAFE REST NOCK LOCATION
    // =========================================================

    const FVector RestPullMeshSpace =
        BowPose->GetRestPullLocationComponentSpace();


    const FVector RestNockWorldLocation =
        BowMesh
        ->GetComponentTransform()
        .TransformPosition(
            RestPullMeshSpace
        );


    RestNockRootLocation =
        BowGrabCollision
        ->GetComponentTransform()
        .InverseTransformPosition(
            RestNockWorldLocation
        );


    // =========================================================
    // SET GAMEPLAY REFERENCE LOCATIONS
    // =========================================================

    NockPoint->SetRelativeLocation(
        RestNockRootLocation
    );


    NockZone->SetRelativeLocation(
        RestNockRootLocation
    );


    ArrowRestPoint->SetRelativeLocation(
        RestNockRootLocation
        +
        FVector(
            0.0f,
            ArrowRestForwardDistance,
            0.0f
        )
    );


    // =========================================================
    // SPAWN STRING HANDLE
    // =========================================================

    if (
        StringHandleClass
        &&
        GetWorld()
    )
    {
        FActorSpawnParameters SpawnParameters;


        SpawnParameters.Owner =
            this;


        SpawnParameters.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn;


        StringHandle =
            GetWorld()->SpawnActor<AArcheryStringHandle>(
                StringHandleClass,
                NockPoint->GetComponentTransform(),
                SpawnParameters
            );


        if (!IsValid(StringHandle))
        {
            UE_LOG(
                LogTemp,
                Error,
                TEXT(
                    "ArcheryBow: Failed to spawn StringHandle."
                )
            );
        }
    }
    else
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryBow: StringHandleClass is not assigned."
            )
        );
    }


    // =========================================================
    // INITIALIZE AIM
    // =========================================================

    if (
        IsValid(BowAim)
        &&
        IsValid(AimMarker)
    )
    {
        BowAim->InitializeAim(
            AimMarker
        );


        BowAim->HideAim();
    }


    UpdateStringVisual();
}


// =============================================================
// END PLAY
// =============================================================

void AArcheryBow::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    StopHaptics();


    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            HapticTimerHandle
        );
    }


    Super::EndPlay(
        EndPlayReason
    );
}


// =============================================================
// TICK
// =============================================================

void AArcheryBow::Tick(
    float DeltaTime
)
{
    Super::Tick(
        DeltaTime
    );


    // =========================================================
    // TRY TO NOCK AN AVAILABLE ARROW
    // =========================================================

    if (!IsValid(CurrentArrow))
    {
        TryNockArrow();
    }


    // =========================================================
    // STRING / ARROW SYNCHRONIZATION
    // =========================================================

    UpdateStringInteraction();

    SyncNockedArrow();

    SyncStringHandleToBow();

    UpdateStringVisual();

    UpdateAimAssist();

    UpdateDrawHaptics();
}


// =============================================================
// GET REST NOCK WORLD LOCATION
// =============================================================

FVector AArcheryBow::GetRestNockWorldLocation() const
{
    if (!IsValid(BowGrabCollision))
    {
        return GetActorLocation();
    }


    return
        BowGrabCollision
        ->GetComponentTransform()
        .TransformPosition(
            RestNockRootLocation
        );
}


// =============================================================
// TRY NOCK ARROW
// =============================================================

void AArcheryBow::TryNockArrow()
{
    if (
        !IsValid(NockZone)
        ||
        !IsValid(NockPoint)
        ||
        IsValid(CurrentArrow)
    )
    {
        return;
    }


    // =========================================================
    // DON'T ACCEPT MORE ARROWS AFTER ROUND FINISHES
    // =========================================================

    if (
        IsValid(GameManager)
        &&
        !GameManager->CanFireArrow()
    )
    {
        return;
    }


    TArray<AActor*> OverlappingActors;


    NockZone->GetOverlappingActors(
        OverlappingActors,
        AArcheryArrow::StaticClass()
    );


    for (AActor* Candidate : OverlappingActors)
    {
        AArcheryArrow* Arrow =
            Cast<AArcheryArrow>(
                Candidate
            );


        if (!IsValid(Arrow))
        {
            continue;
        }


        if (
            Arrow->GetArrowState()
            !=
            EArrowState::Available
        )
        {
            continue;
        }


        const float RearDistance =
            FVector::Distance(
                Arrow->GetArrowNockWorldLocation(),
                NockPoint->GetComponentLocation()
            );


        if (
            RearDistance
            >
            NockZone->GetScaledSphereRadius()
        )
        {
            continue;
        }


        CurrentArrow =
            Arrow;


        CurrentArrow->NockTo(
            NockPoint
        );


        SyncNockedArrow();


        PlayNockEffects();

        PlayNockHaptic();


        if (bDebugNocking)
        {
            UE_LOG(
                LogTemp,
                Log,
                TEXT(
                    "ArcheryBow: Arrow nocked successfully."
                )
            );
        }


        return;
    }
}


// =============================================================
// SYNC NOCKED ARROW
// =============================================================

void AArcheryBow::SyncNockedArrow()
{
    if (
        !IsValid(CurrentArrow)
        ||
        !IsValid(NockPoint)
    )
    {
        return;
    }


    if (
        CurrentArrow->GetArrowState()
        !=
        EArrowState::Nocked
    )
    {
        return;
    }


    // =========================================================
    // MATCH BOW NOCK ROTATION
    // =========================================================

    CurrentArrow->SetActorRotation(
        NockPoint->GetComponentRotation(),
        ETeleportType::TeleportPhysics
    );


    // =========================================================
    // ALIGN ACTUAL ARROW REAR MARKER TO BOW NOCK
    // =========================================================

    const FVector Correction =
        NockPoint->GetComponentLocation()
        -
        CurrentArrow->GetArrowNockWorldLocation();


    CurrentArrow->SetActorLocation(
        CurrentArrow->GetActorLocation()
        +
        Correction,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );
}


// =============================================================
// SYNC STRING HANDLE
// =============================================================

void AArcheryBow::SyncStringHandleToBow()
{
    if (
        !IsValid(StringHandle)
        ||
        !IsValid(NockPoint)
    )
    {
        return;
    }


    /*
     * While held, the VR GrabComponent controls it.
     */
    if (
        StringHandle->IsCurrentlyAttachedToHand()
    )
    {
        return;
    }


    /*
     * When not held, keep it exactly on the bow's NockPoint.
     */
    StringHandle->SetActorLocationAndRotation(
        NockPoint->GetComponentLocation(),
        NockPoint->GetComponentRotation(),
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );
}


// =============================================================
// UPDATE STRING INTERACTION
// =============================================================

void AArcheryBow::UpdateStringInteraction()
{
    if (
        !IsValid(StringHandle)
        ||
        !IsValid(NockPoint)
        ||
        !IsValid(BowGrabCollision)
    )
    {
        return;
    }


    const bool bStringHeld =
        StringHandle->IsCurrentlyAttachedToHand();


    // =========================================================
    // STRING CURRENTLY HELD
    // =========================================================

    if (bStringHeld)
    {
        const FVector RestWorldLocation =
            GetRestNockWorldLocation();


        const FVector HandWorldLocation =
            StringHandle->GetActorLocation();


        /*
         * Bow draw axis:
         * root-local +Y
         */
        const FVector DrawAxisWorld =
            BowGrabCollision
            ->GetComponentTransform()
            .TransformVectorNoScale(
                FVector(
                    0.0f,
                    1.0f,
                    0.0f
                )
            )
            .GetSafeNormal();


        const float RawDrawDistance =
            FVector::DotProduct(
                HandWorldLocation
                -
                RestWorldLocation,
                DrawAxisWorld
            );


        const float SafeMaximumDrawDistance =
            FMath::Max(
                MaximumDrawDistance,
                1.0f
            );


        const float ClampedDrawDistance =
            FMath::Clamp(
                RawDrawDistance,
                0.0f,
                SafeMaximumDrawDistance
            );


        CurrentDrawAlpha =
            ClampedDrawDistance
            /
            SafeMaximumDrawDistance;


        const FVector ClampedWorldLocation =
            RestWorldLocation
            +
            DrawAxisWorld
            *
            ClampedDrawDistance;


        // =====================================================
        // MOVE NOCK POINT
        // =====================================================

        NockPoint->SetWorldLocation(
            ClampedWorldLocation
        );


        // =====================================================
        // CLAMP STRING HANDLE
        // =====================================================

        StringHandle->SetActorLocation(
            ClampedWorldLocation,
            false,
            nullptr,
            ETeleportType::TeleportPhysics
        );


        // =====================================================
        // DEFORM BOW
        // =====================================================

        if (IsValid(BowPose))
        {
            BowPose->ApplyDrawPose(
                CurrentDrawAlpha,
                ClampedWorldLocation
            );
        }


        bStringWasHeldLastFrame =
            true;


        return;
    }


    // =========================================================
    // STRING JUST RELEASED
    // =========================================================

    if (
        bStringWasHeldLastFrame
        &&
        !bStringHeld
    )
    {
        if (
            IsValid(CurrentArrow)
            &&
            CurrentDrawAlpha
            >=
            MinimumFireDrawAlpha
        )
        {
            FireCurrentArrow();
        }


        ResetStringInteraction();
    }


    bStringWasHeldLastFrame =
        false;
}


// =============================================================
// FIRE CURRENT ARROW
// =============================================================

void AArcheryBow::FireCurrentArrow()
{
    if (!IsValid(CurrentArrow))
    {
        return;
    }


    // =========================================================
    // GAME MANAGER CHECK
    // =========================================================

    if (
        IsValid(GameManager)
        &&
        !GameManager->CanFireArrow()
    )
    {
        return;
    }


    AArcheryArrow* ArrowToFire =
        CurrentArrow.Get();


    if (!IsValid(ArrowToFire))
    {
        return;
    }


    const FVector LaunchDirection =
        CalculateLaunchDirection();


    if (LaunchDirection.IsNearlyZero())
    {
        return;
    }


    const float LaunchSpeed =
        CalculateCurrentLaunchSpeed();


    /*
     * IMPORTANT:
     *
     * Clear CurrentArrow BEFORE calling Launch().
     *
     * This prevents the bow from trying to pull the fired
     * arrow back to the NockPoint on the next Tick.
     */
    CurrentArrow =
        nullptr;


    ArrowToFire->Launch(
        LaunchDirection,
        LaunchSpeed
    );


    // =========================================================
    // RELEASE SFX / VFX
    // =========================================================

    PlayReleaseEffects(
        LaunchDirection
    );


    // =========================================================
    // RELEASE HAPTIC
    // =========================================================

    PlayReleaseHaptic();


    // =========================================================
    // GAME MANAGER
    // =========================================================

    if (IsValid(GameManager))
    {
        GameManager->RegisterArrowFired();
    }


    if (bDebugNocking)
    {
        UE_LOG(
            LogTemp,
            Log,
            TEXT(
                "ArcheryBow FIRE | Speed=%.2f | Draw=%.2f | Direction=(%.3f %.3f %.3f)"
            ),
            LaunchSpeed,
            CurrentDrawAlpha,
            LaunchDirection.X,
            LaunchDirection.Y,
            LaunchDirection.Z
        );
    }
}


// =============================================================
// CALCULATE LAUNCH DIRECTION
// =============================================================

FVector AArcheryBow::CalculateLaunchDirection() const
{
    if (
        !IsValid(NockPoint)
        ||
        !IsValid(ArrowRestPoint)
    )
    {
        if (IsValid(BowGrabCollision))
        {
            return
                BowGrabCollision
                ->GetComponentTransform()
                .TransformVectorNoScale(
                    FVector(
                        0.0f,
                        -1.0f,
                        0.0f
                    )
                )
                .GetSafeNormal();
        }


        return FVector::ForwardVector;
    }


    /*
     * =========================================================
     * IMPORTANT - CONFIRMED WORKING DIRECTION
     * =========================================================
     *
     * DO NOT REVERSE THIS.
     *
     * The tested working direction for this bow/arrow asset is:
     *
     * NockPoint - ArrowRestPoint
     */
    const FVector Direction =
        NockPoint->GetComponentLocation()
        -
        ArrowRestPoint->GetComponentLocation();


    return Direction.GetSafeNormal();
}


// =============================================================
// CALCULATE LAUNCH SPEED
// =============================================================

float AArcheryBow::CalculateCurrentLaunchSpeed() const
{
    const float Alpha =
        FMath::Clamp(
            CurrentDrawAlpha,
            0.0f,
            1.0f
        );


    const float PowerAlpha =
        FMath::Pow(
            Alpha,
            DrawPowerExponent
        );


    return
        FMath::Lerp(
            MinimumLaunchSpeed,
            MaximumLaunchSpeed,
            PowerAlpha
        );
}


// =============================================================
// RESET STRING
// =============================================================

void AArcheryBow::ResetStringInteraction()
{
    CurrentDrawAlpha =
        0.0f;


    // =========================================================
    // RESET BOW BONES
    // =========================================================

    if (IsValid(BowPose))
    {
        BowPose->ResetPose();
    }


    // =========================================================
    // RESET NOCK
    // =========================================================

    if (IsValid(NockPoint))
    {
        NockPoint->SetRelativeLocation(
            RestNockRootLocation
        );
    }


    // =========================================================
    // RESET NOCK ZONE
    // =========================================================

    if (IsValid(NockZone))
    {
        NockZone->SetRelativeLocation(
            RestNockRootLocation
        );
    }


    // =========================================================
    // RESET STRING HANDLE
    // =========================================================

    if (
        IsValid(StringHandle)
        &&
        !StringHandle->IsCurrentlyAttachedToHand()
        &&
        IsValid(NockPoint)
    )
    {
        StringHandle->SetActorLocationAndRotation(
            NockPoint->GetComponentLocation(),
            NockPoint->GetComponentRotation(),
            false,
            nullptr,
            ETeleportType::TeleportPhysics
        );
    }


    // =========================================================
    // HIDE AIM
    // =========================================================

    if (IsValid(BowAim))
    {
        BowAim->HideAim();
    }
}


// =============================================================
// UPDATE STRING VISUAL
// =============================================================

void AArcheryBow::UpdateStringVisual()
{
    if (
        !IsValid(BowMesh)
        ||
        !IsValid(NockPoint)
    )
    {
        return;
    }


    const FVector TopWorldLocation =
        BowMesh->GetBoneLocationByName(
            TopStringBone,
            EBoneSpaces::WorldSpace
        );


    const FVector BottomWorldLocation =
        BowMesh->GetBoneLocationByName(
            BottomStringBone,
            EBoneSpaces::WorldSpace
        );


    const FVector CenterWorldLocation =
        NockPoint->GetComponentLocation();


    UpdateStringSegment(
        TopStringVisual,
        TopWorldLocation,
        CenterWorldLocation
    );


    UpdateStringSegment(
        BottomStringVisual,
        CenterWorldLocation,
        BottomWorldLocation
    );
}


// =============================================================
// UPDATE ONE STRING SEGMENT
// =============================================================

void AArcheryBow::UpdateStringSegment(
    UStaticMeshComponent* Segment,
    const FVector& Start,
    const FVector& End
)
{
    if (!IsValid(Segment))
    {
        return;
    }


    const FVector Difference =
        End - Start;


    const float Length =
        Difference.Size();


    if (Length <= KINDA_SMALL_NUMBER)
    {
        Segment->SetVisibility(
            false
        );

        return;
    }


    Segment->SetVisibility(
        true
    );


    Segment->SetWorldLocation(
        (Start + End)
        *
        0.5f
    );


    Segment->SetWorldRotation(
        FRotationMatrix::MakeFromZ(
            Difference.GetSafeNormal()
        ).Rotator()
    );


    /*
     * UE basic Cylinder has approximately 100 cm default height.
     */
    Segment->SetWorldScale3D(
        FVector(
            StringThickness,
            StringThickness,
            Length / 100.0f
        )
    );
}


// =============================================================
// UPDATE AIM ASSIST
// =============================================================

void AArcheryBow::UpdateAimAssist()
{
    if (!IsValid(BowAim))
    {
        return;
    }


    const bool bShouldShowAim =
        bEnableAimAssist
        &&
        IsValid(CurrentArrow)
        &&
        CurrentDrawAlpha
        >=
        AimMinimumDrawAlpha;


    if (!bShouldShowAim)
    {
        BowAim->HideAim();

        return;
    }


    BowAim->UpdateBallisticAim(
        NockPoint->GetComponentLocation(),
        CalculateLaunchDirection(),
        CalculateCurrentLaunchSpeed(),
        AimPredictionGravityScale,
        true
    );
}


// =============================================================
// PLAY NOCK SFX
// =============================================================

void AArcheryBow::PlayNockEffects()
{
    if (
        !IsValid(NockSound)
        ||
        !IsValid(NockPoint)
    )
    {
        return;
    }


    UGameplayStatics::PlaySoundAtLocation(
        this,
        NockSound,
        NockPoint->GetComponentLocation()
    );
}


// =============================================================
// PLAY RELEASE SFX / VFX
// =============================================================

void AArcheryBow::PlayReleaseEffects(
    const FVector& LaunchDirection
)
{
    if (!IsValid(NockPoint))
    {
        return;
    }


    const FVector Location =
        NockPoint->GetComponentLocation();


    // =========================================================
    // RELEASE SOUND
    // =========================================================

    if (IsValid(ReleaseSound))
    {
        UGameplayStatics::PlaySoundAtLocation(
            this,
            ReleaseSound,
            Location
        );
    }


    // =========================================================
    // RELEASE NIAGARA
    // =========================================================

    if (IsValid(ReleaseVFX))
    {
        const FRotator EffectRotation =
            FRotationMatrix::MakeFromX(
                LaunchDirection
            ).Rotator();


        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            this,
            ReleaseVFX,
            Location,
            EffectRotation,
            FVector::OneVector,
            true,
            true,
            ENCPoolMethod::AutoRelease,
            true
        );
    }
}


// =============================================================
// UPDATE DRAW HAPTICS
// =============================================================

void AArcheryBow::UpdateDrawHaptics()
{
    if (!bEnableHaptics)
    {
        return;
    }


    if (!IsValid(StringHandle))
    {
        return;
    }


    // =========================================================
    // NOT HOLDING STRING
    // =========================================================

    if (
        !StringHandle->IsCurrentlyAttachedToHand()
    )
    {
        /*
         * Don't interrupt a short nock/release pulse.
         */
        if (!bTimedHapticActive)
        {
            StopHaptics();
        }


        return;
    }


    // =========================================================
    // DRAWING TAKES CONTROL OF HAPTICS
    // =========================================================

    if (bTimedHapticActive)
    {
        bTimedHapticActive =
            false;


        if (GetWorld())
        {
            GetWorldTimerManager().ClearTimer(
                HapticTimerHandle
            );
        }
    }


    APlayerController* PlayerController =
        UGameplayStatics::GetPlayerController(
            this,
            0
        );


    if (!IsValid(PlayerController))
    {
        return;
    }


    const float DrawAlpha =
        FMath::Clamp(
            CurrentDrawAlpha,
            0.0f,
            1.0f
        );


    /*
     * Do not buzz while simply holding the string
     * at its completely relaxed position.
     */
    if (DrawAlpha <= KINDA_SMALL_NUMBER)
    {
        StopHaptics();

        return;
    }


    const float HapticAmplitude =
        FMath::Lerp(
            DrawHapticMinimumAmplitude,
            DrawHapticMaximumAmplitude,
            DrawAlpha
        );


    PlayerController->SetHapticsByValue(
        FMath::Clamp(
            DrawHapticFrequency,
            0.0f,
            1.0f
        ),
        FMath::Clamp(
            HapticAmplitude,
            0.0f,
            1.0f
        ),
        StringHapticHand
    );
}


// =============================================================
// NOCK HAPTIC
// =============================================================

void AArcheryBow::PlayNockHaptic()
{
    PlayTimedHaptic(
        0.70f,
        NockHapticAmplitude,
        NockHapticDuration
    );
}


// =============================================================
// RELEASE HAPTIC
// =============================================================

void AArcheryBow::PlayReleaseHaptic()
{
    PlayTimedHaptic(
        1.0f,
        ReleaseHapticAmplitude,
        ReleaseHapticDuration
    );
}


// =============================================================
// PLAY TIMED HAPTIC
// =============================================================

void AArcheryBow::PlayTimedHaptic(
    float Frequency,
    float Amplitude,
    float Duration
)
{
    if (!bEnableHaptics)
    {
        return;
    }


    APlayerController* PlayerController =
        UGameplayStatics::GetPlayerController(
            this,
            0
        );


    if (!IsValid(PlayerController))
    {
        return;
    }


    const float SafeFrequency =
        FMath::Clamp(
            Frequency,
            0.0f,
            1.0f
        );


    const float SafeAmplitude =
        FMath::Clamp(
            Amplitude,
            0.0f,
            1.0f
        );


    PlayerController->SetHapticsByValue(
        SafeFrequency,
        SafeAmplitude,
        StringHapticHand
    );


    bTimedHapticActive =
        true;


    if (!GetWorld())
    {
        return;
    }


    GetWorldTimerManager().ClearTimer(
        HapticTimerHandle
    );


    GetWorldTimerManager().SetTimer(
        HapticTimerHandle,
        this,
        &AArcheryBow::StopTimedHaptic,
        FMath::Max(
            Duration,
            0.01f
        ),
        false
    );
}


// =============================================================
// STOP TIMED HAPTIC
// =============================================================

void AArcheryBow::StopTimedHaptic()
{
    bTimedHapticActive =
        false;


    StopHaptics();
}


// =============================================================
// STOP HAPTICS
// =============================================================

void AArcheryBow::StopHaptics()
{
    APlayerController* PlayerController =
        UGameplayStatics::GetPlayerController(
            this,
            0
        );


    if (!IsValid(PlayerController))
    {
        return;
    }


    PlayerController->SetHapticsByValue(
        0.0f,
        0.0f,
        StringHapticHand
    );
}