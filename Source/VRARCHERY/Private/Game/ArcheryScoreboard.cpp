#include "Game/ArcheryScoreboard.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"

#include "Kismet/GameplayStatics.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

#include "Sound/SoundBase.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryScoreboard::AArcheryScoreboard()
{
    PrimaryActorTick.bCanEverTick =
        false;


    Root =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("Root")
        );


    SetRootComponent(
        Root
    );


    BackgroundMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("BackgroundMesh")
        );


    BackgroundMesh->SetupAttachment(
        Root
    );


    BackgroundMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );


    TitleText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("TitleText")
        );


    TitleText->SetupAttachment(
        Root
    );


    TitleText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    TitleText->SetWorldSize(
        22.0f
    );


    TitleText->SetRelativeLocation(
        FVector(0.0f, 0.0f, 90.0f)
    );


    TitleText->SetText(
        FText::FromString(
            TEXT("VR ARCHERY")
        )
    );


    RoundText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("RoundText")
        );


    RoundText->SetupAttachment(
        Root
    );


    RoundText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    RoundText->SetWorldSize(
        18.0f
    );


    RoundText->SetRelativeLocation(
        FVector(0.0f, 0.0f, 55.0f)
    );


    RoundScoreText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("RoundScoreText")
        );


    RoundScoreText->SetupAttachment(
        Root
    );


    RoundScoreText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    RoundScoreText->SetWorldSize(
        16.0f
    );


    RoundScoreText->SetRelativeLocation(
        FVector(0.0f, 0.0f, 20.0f)
    );


    TotalScoreText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("TotalScoreText")
        );


    TotalScoreText->SetupAttachment(
        Root
    );


    TotalScoreText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    TotalScoreText->SetWorldSize(
        16.0f
    );


    TotalScoreText->SetRelativeLocation(
        FVector(0.0f, 0.0f, -15.0f)
    );


    ArrowsText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("ArrowsText")
        );


    ArrowsText->SetupAttachment(
        Root
    );


    ArrowsText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    ArrowsText->SetWorldSize(
        16.0f
    );


    ArrowsText->SetRelativeLocation(
        FVector(0.0f, 0.0f, -50.0f)
    );


    TimerText =
        CreateDefaultSubobject<UTextRenderComponent>(
            TEXT("TimerText")
        );


    TimerText->SetupAttachment(
        Root
    );


    TimerText->SetHorizontalAlignment(
        EHorizTextAligment::EHTA_Center
    );


    TimerText->SetWorldSize(
        16.0f
    );


    TimerText->SetRelativeLocation(
        FVector(0.0f, 0.0f, -85.0f)
    );
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryScoreboard::BeginPlay()
{
    Super::BeginPlay();


    FindManagers();

    BindManagerEvents();

    RefreshScoreboard();
}


// =============================================================
// END PLAY
// =============================================================

void AArcheryScoreboard::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    UnbindManagerEvents();


    Super::EndPlay(
        EndPlayReason
    );
}


// =============================================================
// FIND MANAGERS
// =============================================================

void AArcheryScoreboard::FindManagers()
{
    GameManager =
        Cast<AArcheryGameManager>(
            UGameplayStatics::GetActorOfClass(
                this,
                AArcheryGameManager::StaticClass()
            )
        );


    RoundManager =
        Cast<AArcheryRoundManager>(
            UGameplayStatics::GetActorOfClass(
                this,
                AArcheryRoundManager::StaticClass()
            )
        );
}


// =============================================================
// BIND
// =============================================================

void AArcheryScoreboard::BindManagerEvents()
{
    if (IsValid(GameManager))
    {
        GameManager->OnScoreChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleTotalScoreChanged
        );


        GameManager->OnRoundScoreChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleRoundScoreChanged
        );


        GameManager->OnArrowCountChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleArrowCountChanged
        );


        GameManager->OnRoundStateChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleGameRoundStateChanged
        );
    }


    if (IsValid(RoundManager))
    {
        RoundManager->OnRoundStarted.AddDynamic(
            this,
            &AArcheryScoreboard::HandleRoundStarted
        );


        RoundManager->OnRoundFinished.AddDynamic(
            this,
            &AArcheryScoreboard::HandleRoundFinished
        );


        RoundManager->OnRoundTimerChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleRoundTimerChanged
        );


        RoundManager->OnRoundManagerStateChanged.AddDynamic(
            this,
            &AArcheryScoreboard::HandleRoundManagerStateChanged
        );


        RoundManager->OnGameCompleted.AddDynamic(
            this,
            &AArcheryScoreboard::HandleGameCompleted
        );


        RoundManager->OnGameRestarted.AddDynamic(
            this,
            &AArcheryScoreboard::HandleGameRestarted
        );
    }
}


// =============================================================
// UNBIND
// =============================================================

void AArcheryScoreboard::UnbindManagerEvents()
{
    if (IsValid(GameManager))
    {
        GameManager->OnScoreChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleTotalScoreChanged
        );


        GameManager->OnRoundScoreChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleRoundScoreChanged
        );


        GameManager->OnArrowCountChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleArrowCountChanged
        );


        GameManager->OnRoundStateChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleGameRoundStateChanged
        );
    }


    if (IsValid(RoundManager))
    {
        RoundManager->OnRoundStarted.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleRoundStarted
        );


        RoundManager->OnRoundFinished.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleRoundFinished
        );


        RoundManager->OnRoundTimerChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleRoundTimerChanged
        );


        RoundManager->OnRoundManagerStateChanged.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleRoundManagerStateChanged
        );


        RoundManager->OnGameCompleted.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleGameCompleted
        );


        RoundManager->OnGameRestarted.RemoveDynamic(
            this,
            &AArcheryScoreboard::HandleGameRestarted
        );
    }
}


// =============================================================
// EVENTS
// =============================================================

void AArcheryScoreboard::HandleTotalScoreChanged(
    int32 NewScore,
    int32 AddedScore
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleRoundScoreChanged(
    int32 NewRoundScore,
    int32 AddedScore
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleArrowCountChanged(
    int32 ArrowsRemaining,
    int32 ArrowsFired
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleGameRoundStateChanged(
    EArcheryRoundState NewState
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleRoundStarted(
    int32 RoundNumber,
    FArcheryRoundSettings RoundSettings
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleRoundFinished(
    int32 RoundNumber,
    int32 RoundScore,
    int32 TotalScore
)
{
    RefreshScoreboard();

    PlayRoundCompleteEffects();
}


void AArcheryScoreboard::HandleRoundTimerChanged(
    float TimeRemaining,
    float TimeLimit
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleRoundManagerStateChanged(
    EArcheryRoundManagerState NewState
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleGameCompleted(
    int32 FinalScore
)
{
    RefreshScoreboard();
}


void AArcheryScoreboard::HandleGameRestarted()
{
    RefreshScoreboard();
}


// =============================================================
// REFRESH
// =============================================================

void AArcheryScoreboard::RefreshScoreboard()
{
    if (
        IsValid(RoundManager)
        &&
        RoundManager->IsGameComplete()
    )
    {
        UpdateGameCompleteDisplay();


        return;
    }


    UpdateNormalDisplay();
}


// =============================================================
// NORMAL GAME
// =============================================================

void AArcheryScoreboard::UpdateNormalDisplay()
{
    UpdateRoundText();

    UpdateRoundScoreText();

    UpdateTotalScoreText();

    UpdateArrowsText();

    UpdateTimerText();
}


// =============================================================
// GAME COMPLETE DISPLAY
// =============================================================

void AArcheryScoreboard::UpdateGameCompleteDisplay()
{
    const int32 FinalScore =
        IsValid(GameManager)
        ?
        GameManager->GetTotalScore()
        :
        0;


    RoundText->SetText(
        FText::FromString(
            TEXT(
                "GAME COMPLETE"
            )
        )
    );


    RoundScoreText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "FINAL SCORE\n%d"
                ),
                FinalScore
            )
        )
    );


    TotalScoreText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "%d ROUNDS COMPLETE"
                ),
                IsValid(RoundManager)
                    ?
                    RoundManager->GetTotalRoundCount()
                    :
                    0
            )
        )
    );


    ArrowsText->SetText(
        FText::FromString(
            TEXT(
                "ARROWS\n--"
            )
        )
    );


    TimerText->SetText(
        FText::FromString(
            TEXT(
                "TIME\n--"
            )
        )
    );
}


// =============================================================
// ROUND TEXT
// =============================================================

void AArcheryScoreboard::UpdateRoundText()
{
    if (!IsValid(RoundManager))
    {
        RoundText->SetText(
            FText::FromString(
                TEXT(
                    "ROUND\n--"
                )
            )
        );


        return;
    }


    const int32 TotalRounds =
        FMath::Max(
            RoundManager->GetTotalRoundCount(),
            1
        );


    const int32 CurrentRound =
        FMath::Clamp(
            RoundManager->GetCurrentRoundNumber(),
            1,
            TotalRounds
        );


    RoundText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "ROUND\n%d / %d"
                ),
                CurrentRound,
                TotalRounds
            )
        )
    );
}


// =============================================================
// ROUND SCORE
// =============================================================

void AArcheryScoreboard::UpdateRoundScoreText()
{
    const int32 Score =
        IsValid(GameManager)
        ?
        GameManager->GetRoundScore()
        :
        0;


    RoundScoreText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "ROUND SCORE\n%d"
                ),
                Score
            )
        )
    );
}


// =============================================================
// TOTAL SCORE
// =============================================================

void AArcheryScoreboard::UpdateTotalScoreText()
{
    const int32 Score =
        IsValid(GameManager)
        ?
        GameManager->GetTotalScore()
        :
        0;


    TotalScoreText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "TOTAL SCORE\n%d"
                ),
                Score
            )
        )
    );
}


// =============================================================
// ARROWS
// =============================================================

void AArcheryScoreboard::UpdateArrowsText()
{
    const int32 Remaining =
        IsValid(GameManager)
        ?
        GameManager->GetArrowsRemaining()
        :
        0;


    const int32 Maximum =
        IsValid(GameManager)
        ?
        GameManager->GetMaximumArrows()
        :
        0;


    ArrowsText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "ARROWS LEFT\n%d / %d"
                ),
                Remaining,
                Maximum
            )
        )
    );
}


// =============================================================
// TIMER
// =============================================================

void AArcheryScoreboard::UpdateTimerText()
{
    if (
        !IsValid(RoundManager)
        ||
        !RoundManager->IsCurrentRoundTimed()
    )
    {
        TimerText->SetText(
            FText::FromString(
                TEXT(
                    "TIME\n--"
                )
            )
        );


        return;
    }


    const int32 TotalSeconds =
        FMath::Max(
            0,
            FMath::CeilToInt(
                RoundManager->GetTimeRemaining()
            )
        );


    const int32 Minutes =
        TotalSeconds / 60;


    const int32 Seconds =
        TotalSeconds % 60;


    TimerText->SetText(
        FText::FromString(
            FString::Printf(
                TEXT(
                    "TIME\n%02d:%02d"
                ),
                Minutes,
                Seconds
            )
        )
    );
}


// =============================================================
// ROUND COMPLETE EFFECTS
// =============================================================

void AArcheryScoreboard::PlayRoundCompleteEffects()
{
    if (IsValid(RoundCompleteSound))
    {
        UGameplayStatics::PlaySoundAtLocation(
            this,
            RoundCompleteSound,
            GetActorLocation()
        );
    }


    if (IsValid(RoundCompleteVFX))
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            this,
            RoundCompleteVFX,
            GetActorLocation(),
            GetActorRotation(),
            FVector::OneVector,
            true,
            true,
            ENCPoolMethod::AutoRelease,
            true
        );
    }
}