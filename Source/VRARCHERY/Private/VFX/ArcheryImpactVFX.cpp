#include "VFX/ArcheryImpactVFX.h"

#include "Camera/PlayerCameraManager.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

#include "Engine/StaticMesh.h"

#include "Kismet/GameplayStatics.h"

#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

#include "UObject/ConstructorHelpers.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryImpactVFX::AArcheryImpactVFX()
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
    // ENGINE PLANE
    // =========================================================

    static ConstructorHelpers::FObjectFinder<UStaticMesh>
        PlaneMeshFinder(
            TEXT("/Engine/BasicShapes/Plane.Plane")
        );


    if (PlaneMeshFinder.Succeeded())
    {
        PlaneMesh =
            PlaneMeshFinder.Object;
    }
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryImpactVFX::BeginPlay()
{
    Super::BeginPlay();


    /*
     * Wait for InitializeImpact().
     */
    SetActorTickEnabled(
        false
    );
}


// =============================================================
// INITIALIZE
// =============================================================

void AArcheryImpactVFX::InitializeImpact(
    UMaterialInterface* InDustMaterial,
    const FVector& ImpactNormal
)
{
    if (!IsValid(InDustMaterial))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryImpactVFX: No DustMaterial assigned."
            )
        );


        Destroy();


        return;
    }


    if (!IsValid(PlaneMesh))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryImpactVFX: Engine Plane mesh could not be loaded."
            )
        );


        Destroy();


        return;
    }


    DustMaterial =
        InDustMaterial;


    SurfaceNormal =
        ImpactNormal.GetSafeNormal();


    if (SurfaceNormal.IsNearlyZero())
    {
        SurfaceNormal =
            FVector::ForwardVector;
    }


    CurrentAge =
        0.0f;


    bInitialized =
        true;


    CreateDustSprites();


    SetActorTickEnabled(
        true
    );
}


// =============================================================
// CREATE DUST SPRITES
// =============================================================

void AArcheryImpactVFX::CreateDustSprites()
{
    DustSprites.Empty();


    const int32 SafeCount =
        FMath::Clamp(
            DustSpriteCount,
            1,
            20
        );


    for (
        int32 Index = 0;
        Index < SafeCount;
        ++Index
    )
    {
        // =====================================================
        // CREATE PLANE
        // =====================================================

        UStaticMeshComponent* SpriteMesh =
            NewObject<UStaticMeshComponent>(
                this
            );


        if (!IsValid(SpriteMesh))
        {
            continue;
        }


        SpriteMesh->SetStaticMesh(
            PlaneMesh
        );


        SpriteMesh->SetupAttachment(
            Root
        );


        SpriteMesh->SetCollisionEnabled(
            ECollisionEnabled::NoCollision
        );


        SpriteMesh->SetGenerateOverlapEvents(
            false
        );


        SpriteMesh->SetCastShadow(
            false
        );


        SpriteMesh->SetReceivesDecals(
            false
        );


        SpriteMesh->SetCanEverAffectNavigation(
            false
        );


        SpriteMesh->RegisterComponent();


        // =====================================================
        // MATERIAL
        // =====================================================

        UMaterialInstanceDynamic* DynamicMaterial =
            UMaterialInstanceDynamic::Create(
                DustMaterial,
                this
            );


        if (IsValid(DynamicMaterial))
        {
            DynamicMaterial->SetVectorParameterValue(
                TintParameterName,
                DustColor
            );


            DynamicMaterial->SetScalarParameterValue(
                OpacityParameterName,
                0.0f
            );


            SpriteMesh->SetMaterial(
                0,
                DynamicMaterial
            );
        }


        // =====================================================
        // RANDOM SIZE
        // =====================================================

        const float StartSize =
            FMath::FRandRange(
                FMath::Min(
                    InitialSizeRange.X,
                    InitialSizeRange.Y
                ),
                FMath::Max(
                    InitialSizeRange.X,
                    InitialSizeRange.Y
                )
            );


        const float EndSize =
            FMath::FRandRange(
                FMath::Min(
                    FinalSizeRange.X,
                    FinalSizeRange.Y
                ),
                FMath::Max(
                    FinalSizeRange.X,
                    FinalSizeRange.Y
                )
            );


        /*
         * Engine BasicShapes Plane is approximately
         * 100 cm across.
         *
         * Scale 0.03 -> approximately 3 cm.
         */
        const float StartScale =
            StartSize / 100.0f;


        SpriteMesh->SetWorldScale3D(
            FVector(
                StartScale,
                StartScale,
                StartScale
            )
        );


        // =====================================================
        // SMALL RANDOM STARTING OFFSET
        // =====================================================

        const FVector RandomOffset =
            GenerateDustDirection()
            *
            FMath::FRandRange(
                0.0f,
                2.0f
            );


        SpriteMesh->SetWorldLocation(
            GetActorLocation()
            +
            SurfaceNormal * 1.0f
            +
            RandomOffset
        );


        // =====================================================
        // VELOCITY
        // =====================================================

        const FVector DustDirection =
            GenerateDustDirection();


        const float InitialSpeed =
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


        FArcheryDustSprite DustSprite;


        DustSprite.MeshComponent =
            SpriteMesh;


        DustSprite.DynamicMaterial =
            DynamicMaterial;


        DustSprite.StartSize =
            StartSize;


        DustSprite.EndSize =
            EndSize;


        DustSprite.Velocity =
            DustDirection * InitialSpeed
            +
            FVector::UpVector * UpwardDrift;


        DustSprite.RotationSpeed =
            FMath::FRandRange(
                -60.0f,
                60.0f
            );


        DustSprite.RotationAngle =
            FMath::FRandRange(
                0.0f,
                360.0f
            );


        DustSprites.Add(
            DustSprite
        );
    }
}


// =============================================================
// RANDOM DUST DIRECTION
// =============================================================

FVector AArcheryImpactVFX::GenerateDustDirection() const
{
    /*
     * Begin with the actual target-surface normal.
     *
     * Then introduce random spread.
     */

    const FVector RandomVector =
        FMath::VRand();


    FVector Direction =
        SurfaceNormal
        +
        RandomVector
        *
        DirectionSpread;


    /*
     * Keep most particles travelling outward rather than
     * backwards through the target.
     */
    if (
        FVector::DotProduct(
            Direction,
            SurfaceNormal
        )
        <
        0.15f
    )
    {
        Direction +=
            SurfaceNormal;
    }


    return
        Direction.GetSafeNormal();
}


// =============================================================
// TICK
// =============================================================

void AArcheryImpactVFX::Tick(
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
        EffectLifetime
    )
    {
        Destroy();


        return;
    }


    UpdateDustSprites(
        DeltaTime
    );
}


// =============================================================
// UPDATE SPRITES
// =============================================================

void AArcheryImpactVFX::UpdateDustSprites(
    float DeltaTime
)
{
    const float SafeLifetime =
        FMath::Max(
            EffectLifetime,
            0.01f
        );


    const float NormalizedAge =
        FMath::Clamp(
            CurrentAge / SafeLifetime,
            0.0f,
            1.0f
        );


    const float Opacity =
        CalculateOpacity(
            NormalizedAge
        );


    /*
     * Smooth expansion.
     */
    const float ExpansionAlpha =
        FMath::InterpEaseOut(
            0.0f,
            1.0f,
            NormalizedAge,
            2.0f
        );


    for (
        FArcheryDustSprite& Sprite :
        DustSprites
    )
    {
        if (!IsValid(Sprite.MeshComponent))
        {
            continue;
        }


        // =====================================================
        // MOVE
        // =====================================================

        const FVector NewLocation =
            Sprite.MeshComponent
            ->GetComponentLocation()
            +
            Sprite.Velocity
            *
            DeltaTime;


        Sprite.MeshComponent
        ->SetWorldLocation(
            NewLocation
        );


        // =====================================================
        // DRAG
        // =====================================================

        Sprite.Velocity =
            FMath::VInterpTo(
                Sprite.Velocity,
                FVector::ZeroVector,
                DeltaTime,
                DragStrength
            );


        // =====================================================
        // EXPAND
        // =====================================================

        const float CurrentSize =
            FMath::Lerp(
                Sprite.StartSize,
                Sprite.EndSize,
                ExpansionAlpha
            );


        const float CurrentScale =
            CurrentSize / 100.0f;


        Sprite.MeshComponent
        ->SetWorldScale3D(
            FVector(
                CurrentScale,
                CurrentScale,
                CurrentScale
            )
        );


        // =====================================================
        // ROTATE
        // =====================================================

        Sprite.RotationAngle +=
            Sprite.RotationSpeed
            *
            DeltaTime;


        // =====================================================
        // FACE CAMERA
        // =====================================================

        FaceSpriteTowardPlayer(
            Sprite
        );


        // =====================================================
        // FADE
        // =====================================================

        if (IsValid(Sprite.DynamicMaterial))
        {
            Sprite.DynamicMaterial
            ->SetScalarParameterValue(
                OpacityParameterName,
                Opacity
            );


            Sprite.DynamicMaterial
            ->SetVectorParameterValue(
                TintParameterName,
                DustColor
            );
        }
    }
}


// =============================================================
// OPACITY CURVE
// =============================================================

float AArcheryImpactVFX::CalculateOpacity(
    float NormalizedAge
) const
{
    /*
     * 0.00 -> invisible
     * 0.10 -> maximum opacity
     * 1.00 -> invisible
     *
     * This produces:
     *
     * quick appearance
     * -> soft dust
     * -> dissolve
     */

    if (NormalizedAge <= 0.10f)
    {
        return
            FMath::Lerp(
                0.0f,
                MaximumOpacity,
                NormalizedAge / 0.10f
            );
    }


    const float FadeAlpha =
        FMath::Clamp(
            (NormalizedAge - 0.10f)
            /
            0.90f,
            0.0f,
            1.0f
        );


    return
        FMath::Lerp(
            MaximumOpacity,
            0.0f,
            FMath::InterpEaseIn(
                0.0f,
                1.0f,
                FadeAlpha,
                1.5f
            )
        );
}


// =============================================================
// FACE PLAYER
// =============================================================

void AArcheryImpactVFX::FaceSpriteTowardPlayer(
    FArcheryDustSprite& Sprite
)
{
    if (!IsValid(Sprite.MeshComponent))
    {
        return;
    }


    APlayerCameraManager* CameraManager =
        UGameplayStatics::GetPlayerCameraManager(
            this,
            0
        );


    if (!IsValid(CameraManager))
    {
        return;
    }


    const FVector SpriteLocation =
        Sprite.MeshComponent
        ->GetComponentLocation();


    const FVector ToCamera =
        CameraManager->GetCameraLocation()
        -
        SpriteLocation;


    if (ToCamera.IsNearlyZero())
    {
        return;
    }


    /*
     * The engine Plane faces along its local +Z normal.
     *
     * MakeFromZ therefore points the plane surface
     * towards the player's camera.
     */

    FRotator NewRotation =
        FRotationMatrix::MakeFromZ(
            ToCamera.GetSafeNormal()
        ).Rotator();


    NewRotation.Roll +=
        Sprite.RotationAngle;


    Sprite.MeshComponent
    ->SetWorldRotation(
        NewRotation
    );
}