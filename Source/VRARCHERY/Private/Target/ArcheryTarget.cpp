#include "Target/ArcheryTarget.h"

#include "Arrow/ArcheryArrow.h"

#include "Game/ArcheryGameManager.h"

#include "Target/TargetScoringComponent.h"

#include "VFX/ArcheryImpactVFX.h"
#include "VFX/ArcheryVFXComponent.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"

#include "Engine/World.h"

#include "Kismet/GameplayStatics.h"

#include "Materials/MaterialInterface.h"

#include "Sound/SoundBase.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryTarget::AArcheryTarget()
{
    PrimaryActorTick.bCanEverTick =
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
    // TARGET MESH
    // =========================================================

    TargetMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("TargetMesh")
        );


    TargetMesh->SetupAttachment(
        Root
    );


    TargetMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    // =========================================================
    // HIT COLLISION
    // =========================================================

    HitCollision =
        CreateDefaultSubobject<UBoxComponent>(
            TEXT("HitCollision")
        );


    HitCollision->SetupAttachment(
        Root
    );


    HitCollision->SetCollisionEnabled(
        ECollisionEnabled::QueryAndPhysics
    );


    HitCollision->SetCollisionResponseToAllChannels(
        ECollisionResponse::ECR_Ignore
    );


    HitCollision->SetCollisionResponseToChannel(
        ECC_Visibility,
        ECollisionResponse::ECR_Block
    );


    // =========================================================
    // TARGET CENTER
    // =========================================================

    TargetCenter =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("TargetCenter")
        );


    TargetCenter->SetupAttachment(
        Root
    );


    // =========================================================
    // SCORE TEXT
    // =========================================================

    ScoreText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("ScoreText")
        );


    ScoreText->SetupAttachment(
        Root
    );


    ScoreText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    ScoreText->SetVerticalAlignment(
        EVerticalTextAligment::EVRTA_TextCenter
    );


    ScoreText->SetWorldSize(
        20.0f
    );


    ScoreText->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    // =========================================================
    // SCORING
    // =========================================================

    ScoringComponent =
        CreateDefaultSubobject<UTargetScoringComponent>(
            TEXT("ScoringComponent")
        );


    // =========================================================
    // OPTIONAL NIAGARA CONTROLLER
    // =========================================================

    VFXComponent =
        CreateDefaultSubobject<UArcheryVFXComponent>(
            TEXT("VFXComponent")
        );


    // =========================================================
    // C++ IMPACT CLASS
    // =========================================================

    ImpactVFXClass =
        AArcheryImpactVFX::StaticClass();
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryTarget::BeginPlay()
{
    Super::BeginPlay();


    FindGameManager();


    TargetTotalScore =
        0;


    ScoredArrows.Empty();


    UpdateScoreText();
}


// =============================================================
// FIND GAME MANAGER
// =============================================================

void AArcheryTarget::FindGameManager()
{
    if (IsValid(GameManager))
    {
        return;
    }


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
                "ArcheryTarget: ArcheryGameManager not found."
            )
        );
    }
}


// =============================================================
// REGISTER ARROW HIT
// =============================================================

int32 AArcheryTarget::RegisterArrowHit(
    AArcheryArrow* Arrow,
    const FHitResult& HitResult
)
{
    if (!IsValid(Arrow))
    {
        return 0;
    }


    // =========================================================
    // DUPLICATE PROTECTION
    // =========================================================

    if (ScoredArrows.Contains(Arrow))
    {
        return 0;
    }


    ScoredArrows.Add(
        Arrow
    );


    // =========================================================
    // HIT INFORMATION
    // =========================================================

    const FVector ImpactPoint =
        HitResult.ImpactPoint;


    FVector ImpactNormal =
        HitResult.ImpactNormal.GetSafeNormal();


    if (ImpactNormal.IsNearlyZero())
    {
        ImpactNormal =
            HitResult.Normal.GetSafeNormal();
    }


    if (ImpactNormal.IsNearlyZero())
    {
        ImpactNormal =
            GetActorForwardVector();
    }


    // =========================================================
    // SCORE
    // =========================================================

    const int32 Score =
        CalculateScoreFromImpact(
            ImpactPoint
        );


    // =========================================================
    // ZERO SCORE HIT
    // =========================================================

    if (Score <= 0)
    {
        PlayHitFeedback(
            0,
            ImpactPoint,
            ImpactNormal
        );


        return 0;
    }


    // =========================================================
    // LOCAL SCORE
    // =========================================================

    TargetTotalScore +=
        Score;


    // =========================================================
    // GLOBAL SCORE
    // =========================================================

    if (!IsValid(GameManager))
    {
        FindGameManager();
    }


    if (IsValid(GameManager))
    {
        GameManager->RegisterScore(
            Score
        );
    }


    // =========================================================
    // DISPLAY
    // =========================================================

    UpdateScoreText();


    // =========================================================
    // FEEDBACK
    // =========================================================

    PlayHitFeedback(
        Score,
        ImpactPoint,
        ImpactNormal
    );


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryTarget: Arrow scored %d | TargetTotal=%d"
        ),
        Score,
        TargetTotalScore
    );


    return Score;
}


// =============================================================
// CALCULATE SCORE
// =============================================================

int32 AArcheryTarget::CalculateScoreFromImpact(
    const FVector& ImpactPoint
) const
{
    if (!IsValid(TargetCenter))
    {
        return 0;
    }


    const FVector LocalImpactPoint =
        TargetCenter
        ->GetComponentTransform()
        .InverseTransformPosition(
            ImpactPoint
        );


    if (IsValid(ScoringComponent))
    {
        return
            ScoringComponent->CalculateScore(
                LocalImpactPoint
            );
    }


    // =========================================================
    // FALLBACK
    // =========================================================

    const float RadialDistance =
        FVector2D(
            LocalImpactPoint.X,
            LocalImpactPoint.Z
        ).Size();


    if (RadialDistance <= 5.0f)
    {
        return 10;
    }


    if (RadialDistance <= 10.0f)
    {
        return 8;
    }


    if (RadialDistance <= 15.0f)
    {
        return 6;
    }


    if (RadialDistance <= 20.0f)
    {
        return 4;
    }


    if (RadialDistance <= 25.0f)
    {
        return 2;
    }


    return 0;
}


// =============================================================
// HIT FEEDBACK
// =============================================================

void AArcheryTarget::PlayHitFeedback(
    int32 Score,
    const FVector& ImpactPoint,
    const FVector& ImpactNormal
)
{
    const bool bBullseye =
        Score >= BullseyeScore;


    // =========================================================
    // AUDIO
    // =========================================================

    if (bBullseye)
    {
        if (IsValid(BullseyeSound))
        {
            UGameplayStatics::PlaySoundAtLocation(
                this,
                BullseyeSound,
                ImpactPoint
            );
        }
        else if (IsValid(ImpactSound))
        {
            UGameplayStatics::PlaySoundAtLocation(
                this,
                ImpactSound,
                ImpactPoint
            );
        }
    }
    else
    {
        if (IsValid(ImpactSound))
        {
            UGameplayStatics::PlaySoundAtLocation(
                this,
                ImpactSound,
                ImpactPoint
            );
        }
    }


    // =========================================================
    // C++ DUST
    // =========================================================

    if (bEnableCppImpactDust)
    {
        SpawnCppImpactDust(
            ImpactPoint,
            ImpactNormal
        );
    }


    // =========================================================
    // OPTIONAL BULLSEYE NIAGARA
    // =========================================================

    /*
     * Normal impact no longer calls PlayImpact().
     *
     * Therefore the old giant Niagara dot cannot appear
     * for standard arrow hits.
     *
     * Bullseye can still use Niagara later if desired.
     */

    if (
        bBullseye
        &&
        IsValid(VFXComponent)
    )
    {
        VFXComponent->PlayBullseye(
            ImpactPoint,
            ImpactNormal
        );
    }
}


// =============================================================
// SPAWN C++ DUST
// =============================================================

void AArcheryTarget::SpawnCppImpactDust(
    const FVector& ImpactPoint,
    const FVector& ImpactNormal
)
{
    if (!GetWorld())
    {
        return;
    }


    if (!IsValid(ImpactDustMaterial))
    {
        /*
         * Do not spam the output log for every hit.
         *
         * Just skip the visual if no material has been
         * assigned.
         */
        return;
    }


    TSubclassOf<AArcheryImpactVFX> ClassToSpawn =
        ImpactVFXClass;


    if (!ClassToSpawn)
    {
        ClassToSpawn =
            AArcheryImpactVFX::StaticClass();
    }


    /*
     * Push the effect slightly outward from the target
     * so the translucent planes do not intersect/z-fight
     * with the target surface.
     */

    FVector SafeNormal =
        ImpactNormal.GetSafeNormal();


    if (SafeNormal.IsNearlyZero())
    {
        SafeNormal =
            GetActorForwardVector();
    }


    const FVector SpawnLocation =
        ImpactPoint
        +
        SafeNormal
        *
        1.5f;


    const FTransform SpawnTransform(
        SafeNormal.Rotation(),
        SpawnLocation
    );


    AArcheryImpactVFX* ImpactEffect =
        GetWorld()->SpawnActorDeferred<AArcheryImpactVFX>(
            ClassToSpawn,
            SpawnTransform,
            this,
            nullptr,
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn
        );


    if (!IsValid(ImpactEffect))
    {
        return;
    }


    UGameplayStatics::FinishSpawningActor(
        ImpactEffect,
        SpawnTransform
    );


    ImpactEffect->InitializeImpact(
        ImpactDustMaterial,
        SafeNormal
    );
}


// =============================================================
// RESET
// =============================================================

void AArcheryTarget::ResetTarget()
{
    TargetTotalScore =
        0;


    ScoredArrows.Empty();


    UpdateScoreText();


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryTarget: Target reset."
        )
    );
}


// =============================================================
// SCORE TEXT
// =============================================================

void AArcheryTarget::UpdateScoreText()
{
    if (!IsValid(ScoreText))
    {
        return;
    }


    ScoreText->SetVisibility(
        bShowTargetScore
    );


    if (!bShowTargetScore)
    {
        return;
    }


    ScoreText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "TARGET SCORE\n%d"
                ),
                TargetTotalScore
            )
        )
    );
}


// =============================================================
// GET TARGET SCORE
// =============================================================

int32 AArcheryTarget::GetTargetTotalScore() const
{
    return
        TargetTotalScore;
}


// =============================================================
// GET TARGET CENTER
// =============================================================

USceneComponent*
AArcheryTarget::GetTargetCenter() const
{
    return
        TargetCenter.Get();
}