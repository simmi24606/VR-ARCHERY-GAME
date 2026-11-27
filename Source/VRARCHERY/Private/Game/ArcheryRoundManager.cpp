#include "Game/ArcheryRoundManager.h"

#include "Arrow/ArcheryArrow.h"

#include "Game/ArcheryGameManager.h"

#include "Target/ArcheryTarget.h"

#include "VFX/ArcheryCelebrationVFX.h"

#include "Camera/PlayerCameraManager.h"

#include "Engine/World.h"

#include "Kismet/GameplayStatics.h"

#include "Materials/MaterialInterface.h"

#include "Sound/SoundBase.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryRoundManager::AArcheryRoundManager()
{
    PrimaryActorTick.bCanEverTick =
        true;


    PrimaryActorTick.bStartWithTickEnabled =
        false;


    CelebrationVFXClass =
        AArcheryCelebrationVFX::StaticClass();


    InitializeDefaultRounds();
}


// =============================================================
// DEFAULT ROUNDS
// =============================================================

void AArcheryRoundManager::InitializeDefaultRounds()
{
    Rounds.Empty();


    // =========================================================
    // ROUND 1
    // =========================================================

    FArcheryRoundSettings Round1;


    Round1.RoundName =
        FText::FromString(
            TEXT("Round 1 - Static")
        );


    Round1.ArrowCount =
        5;


    Round1.bUseTimer =
        false;


    Round1.TimeLimit =
        60.0f;


    Round1.TargetLocationOffset =
        FVector::ZeroVector;


    Round1.MovementMode =
        EArcheryTargetMovementMode::Static;


    Round1.MovementSpeed =
        0.0f;


    Round1.HorizontalMoveDistance =
        0.0f;


    Round1.VerticalMoveDistance =
        0.0f;


    Rounds.Add(
        Round1
    );


    // =========================================================
    // ROUND 2
    // =========================================================

    FArcheryRoundSettings Round2;


    Round2.RoundName =
        FText::FromString(
            TEXT("Round 2 - Slow Movement")
        );


    Round2.ArrowCount =
        5;


    Round2.bUseTimer =
        false;


    Round2.TimeLimit =
        60.0f;


    Round2.TargetLocationOffset =
        FVector::ZeroVector;


    Round2.MovementMode =
        EArcheryTargetMovementMode::Horizontal;


    Round2.MovementSpeed =
        35.0f;


    Round2.HorizontalMoveDistance =
        100.0f;


    Round2.VerticalMoveDistance =
        0.0f;


    Rounds.Add(
        Round2
    );


    // =========================================================
    // ROUND 3
    // =========================================================

    FArcheryRoundSettings Round3;


    Round3.RoundName =
        FText::FromString(
            TEXT("Round 3 - Faster Movement")
        );


    Round3.ArrowCount =
        6;


    Round3.bUseTimer =
        false;


    Round3.TimeLimit =
        60.0f;


    Round3.TargetLocationOffset =
        FVector::ZeroVector;


    Round3.MovementMode =
        EArcheryTargetMovementMode::Horizontal;


    Round3.MovementSpeed =
        60.0f;


    Round3.HorizontalMoveDistance =
        150.0f;


    Round3.VerticalMoveDistance =
        0.0f;


    Rounds.Add(
        Round3
    );


    // =========================================================
    // ROUND 4
    // =========================================================

    FArcheryRoundSettings Round4;


    Round4.RoundName =
        FText::FromString(
            TEXT("Round 4 - Advanced Movement")
        );


    Round4.ArrowCount =
        7;


    Round4.bUseTimer =
        true;


    Round4.TimeLimit =
        60.0f;


    Round4.TargetLocationOffset =
        FVector::ZeroVector;


    Round4.MovementMode =
        EArcheryTargetMovementMode::HorizontalVertical;


    Round4.MovementSpeed =
        80.0f;


    Round4.HorizontalMoveDistance =
        180.0f;


    Round4.VerticalMoveDistance =
        60.0f;


    Rounds.Add(
        Round4
    );


    // =========================================================
    // ROUND 5
    // =========================================================

    FArcheryRoundSettings Round5;


    Round5.RoundName =
        FText::FromString(
            TEXT("Round 5 - Final Challenge")
        );


    Round5.ArrowCount =
        8;


    Round5.bUseTimer =
        true;


    Round5.TimeLimit =
        45.0f;


    Round5.TargetLocationOffset =
        FVector::ZeroVector;


    Round5.MovementMode =
        EArcheryTargetMovementMode::HorizontalVertical;


    Round5.MovementSpeed =
        110.0f;


    Round5.HorizontalMoveDistance =
        220.0f;


    Round5.VerticalMoveDistance =
        100.0f;


    Rounds.Add(
        Round5
    );
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryRoundManager::BeginPlay()
{
    Super::BeginPlay();


    SetActorTickEnabled(
        false
    );


    FindGameManager();

    FindTarget();

    CaptureInitialTargetTransform();


    if (Rounds.IsEmpty())
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryRoundManager: No rounds configured."
            )
        );


        return;
    }


    if (bStartFirstRoundAutomatically)
    {
        StartGame();
    }
}


// =============================================================
// END PLAY
// =============================================================

void AArcheryRoundManager::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    SetActorTickEnabled(
        false
    );


    StopRoundTimer();


    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            FinalArrowSettleTimerHandle
        );


        GetWorldTimerManager().ClearTimer(
            NextRoundTimerHandle
        );


        GetWorldTimerManager().ClearTimer(
            GameRestartTimerHandle
        );
    }


    Super::EndPlay(
        EndPlayReason
    );
}


// =============================================================
// TICK
// =============================================================

void AArcheryRoundManager::Tick(
    float DeltaTime
)
{
    Super::Tick(
        DeltaTime
    );


    if (
        RoundManagerState
        !=
        EArcheryRoundManagerState::RoundActive
    )
    {
        return;
    }


    UpdateTargetMovement(
        DeltaTime
    );
}


// =============================================================
// FIND GAME MANAGER
// =============================================================

void AArcheryRoundManager::FindGameManager()
{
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
            Error,
            TEXT(
                "ArcheryRoundManager: GameManager not found."
            )
        );


        return;
    }


    GameManager->SetRoundManager(
        this
    );
}


// =============================================================
// FIND TARGET
// =============================================================

void AArcheryRoundManager::FindTarget()
{
    if (IsValid(Target))
    {
        return;
    }


    Target =
        Cast<AArcheryTarget>(
            UGameplayStatics::GetActorOfClass(
                this,
                AArcheryTarget::StaticClass()
            )
        );


    if (!IsValid(Target))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryRoundManager: Target not found."
            )
        );
    }
}


// =============================================================
// TARGET INITIAL TRANSFORM
// =============================================================

void AArcheryRoundManager::CaptureInitialTargetTransform()
{
    if (!IsValid(Target))
    {
        return;
    }


    OriginalTargetLocation =
        Target->GetActorLocation();


    CurrentRoundTargetCenter =
        OriginalTargetLocation;


    TargetMovementRight =
        Target
        ->GetActorRightVector()
        .GetSafeNormal();


    TargetMovementUp =
        Target
        ->GetActorUpVector()
        .GetSafeNormal();


    bTargetInitialTransformCaptured =
        true;
}


// =============================================================
// START GAME
// =============================================================

void AArcheryRoundManager::StartGame()
{
    if (Rounds.IsEmpty())
    {
        return;
    }


    if (!IsValid(GameManager))
    {
        FindGameManager();


        if (!IsValid(GameManager))
        {
            return;
        }
    }


    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            GameRestartTimerHandle
        );
    }


    GameManager->ResetGame();


    CurrentRoundIndex =
        0;


    TimeRemaining =
        0.0f;


    TargetMovementPhase =
        0.0f;


    bRoundCompletionRequested =
        false;


    SetRoundManagerState(
        EArcheryRoundManagerState::Waiting
    );


    StartCurrentRound();
}


// =============================================================
// RESTART GAME
// =============================================================

void AArcheryRoundManager::RestartGame()
{
    StopRoundTimer();


    SetActorTickEnabled(
        false
    );


    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            FinalArrowSettleTimerHandle
        );


        GetWorldTimerManager().ClearTimer(
            NextRoundTimerHandle
        );


        GetWorldTimerManager().ClearTimer(
            GameRestartTimerHandle
        );
    }


    DestroyAllRoundArrows();


    if (IsValid(Target))
    {
        Target->ResetTarget();


        if (bTargetInitialTransformCaptured)
        {
            Target->SetActorLocation(
                OriginalTargetLocation,
                false,
                nullptr,
                ETeleportType::TeleportPhysics
            );
        }
    }


    if (!IsValid(GameManager))
    {
        FindGameManager();
    }


    if (!IsValid(GameManager))
    {
        return;
    }


    GameManager->ResetGame();


    CurrentRoundIndex =
        0;


    TimeRemaining =
        0.0f;


    TargetMovementPhase =
        0.0f;


    bRoundCompletionRequested =
        false;


    CurrentRoundTargetCenter =
        OriginalTargetLocation;


    SetRoundManagerState(
        EArcheryRoundManagerState::Waiting
    );


    OnGameRestarted.Broadcast();


    StartCurrentRound();


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryRoundManager: Game restarted."
        )
    );
}


// =============================================================
// START ROUND
// =============================================================

void AArcheryRoundManager::StartCurrentRound()
{
    if (!HasValidCurrentRound())
    {
        FinishGame();

        return;
    }


    if (!IsValid(GameManager))
    {
        FindGameManager();


        if (!IsValid(GameManager))
        {
            return;
        }
    }


    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            FinalArrowSettleTimerHandle
        );


        GetWorldTimerManager().ClearTimer(
            NextRoundTimerHandle
        );
    }


    bRoundCompletionRequested =
        false;


    TargetMovementPhase =
        0.0f;


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    GameManager->StartRoundWithArrowCount(
        Settings.ArrowCount
    );


    ApplyCurrentRoundTargetSettings();


    SetRoundManagerState(
        EArcheryRoundManagerState::RoundActive
    );


    ConfigureTargetTick();


    if (Settings.bUseTimer)
    {
        TimeRemaining =
            FMath::Max(
                Settings.TimeLimit,
                1.0f
            );


        StartRoundTimer();
    }
    else
    {
        TimeRemaining =
            0.0f;


        StopRoundTimer();


        OnRoundTimerChanged.Broadcast(
            0.0f,
            0.0f
        );
    }


    OnRoundStarted.Broadcast(
        GetCurrentRoundNumber(),
        Settings
    );


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryRoundManager: ROUND %d/%d STARTED"
        ),
        GetCurrentRoundNumber(),
        GetTotalRoundCount()
    );
}


// =============================================================
// TARGET SETTINGS
// =============================================================

void AArcheryRoundManager::ApplyCurrentRoundTargetSettings()
{
    if (
        !HasValidCurrentRound()
        ||
        !IsValid(Target)
    )
    {
        return;
    }


    if (!bTargetInitialTransformCaptured)
    {
        CaptureInitialTargetTransform();
    }


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    CurrentRoundTargetCenter =
        OriginalTargetLocation
        +
        Settings.TargetLocationOffset;


    Target->SetActorLocation(
        CurrentRoundTargetCenter,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );


    TargetMovementRight =
        Target
        ->GetActorRightVector()
        .GetSafeNormal();


    TargetMovementUp =
        Target
        ->GetActorUpVector()
        .GetSafeNormal();


    TargetMovementPhase =
        0.0f;
}


void AArcheryRoundManager::ResetTargetToRoundCenter()
{
    if (!IsValid(Target))
    {
        return;
    }


    Target->SetActorLocation(
        CurrentRoundTargetCenter,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );


    TargetMovementPhase =
        0.0f;
}


// =============================================================
// MOVEMENT
// =============================================================

void AArcheryRoundManager::ConfigureTargetTick()
{
    if (!HasValidCurrentRound())
    {
        SetActorTickEnabled(
            false
        );


        return;
    }


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    const bool bShouldMove =
        IsValid(Target)
        &&
        Settings.MovementMode
            !=
            EArcheryTargetMovementMode::Static
        &&
        Settings.MovementSpeed > 0.0f;


    SetActorTickEnabled(
        bShouldMove
    );
}


void AArcheryRoundManager::UpdateTargetMovement(
    float DeltaTime
)
{
    if (
        !HasValidCurrentRound()
        ||
        !IsValid(Target)
    )
    {
        return;
    }


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    if (
        Settings.MovementMode
        ==
        EArcheryTargetMovementMode::Static
    )
    {
        return;
    }


    const float MaximumAmplitude =
        FMath::Max3(
            Settings.HorizontalMoveDistance,
            Settings.VerticalMoveDistance,
            1.0f
        );


    const float PhaseSpeed =
        FMath::Max(
            Settings.MovementSpeed,
            0.0f
        )
        /
        MaximumAmplitude;


    TargetMovementPhase +=
        DeltaTime
        *
        PhaseSpeed;


    float HorizontalOffset =
        0.0f;


    float VerticalOffset =
        0.0f;


    switch (Settings.MovementMode)
    {
        case EArcheryTargetMovementMode::Horizontal:
        {
            HorizontalOffset =
                FMath::Sin(
                    TargetMovementPhase
                )
                *
                Settings.HorizontalMoveDistance;

            break;
        }


        case EArcheryTargetMovementMode::Vertical:
        {
            VerticalOffset =
                FMath::Sin(
                    TargetMovementPhase
                )
                *
                Settings.VerticalMoveDistance;

            break;
        }


        case EArcheryTargetMovementMode::HorizontalVertical:
        {
            HorizontalOffset =
                FMath::Sin(
                    TargetMovementPhase
                )
                *
                Settings.HorizontalMoveDistance;


            VerticalOffset =
                FMath::Sin(
                    TargetMovementPhase
                    *
                    0.73f
                )
                *
                Settings.VerticalMoveDistance;

            break;
        }


        default:
        {
            break;
        }
    }


    Target->SetActorLocation(
        CurrentRoundTargetCenter
        +
        TargetMovementRight
        *
        HorizontalOffset
        +
        TargetMovementUp
        *
        VerticalOffset,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );
}


// =============================================================
// FINAL ARROW
// =============================================================

void AArcheryRoundManager::NotifyRoundArrowLimitReached()
{
    if (
        RoundManagerState
        !=
        EArcheryRoundManagerState::RoundActive
        ||
        bRoundCompletionRequested
    )
    {
        return;
    }


    bRoundCompletionRequested =
        true;


    BeginFinalArrowSettle();
}


void AArcheryRoundManager::BeginFinalArrowSettle()
{
    StopRoundTimer();


    SetActorTickEnabled(
        false
    );


    SetRoundManagerState(
        EArcheryRoundManagerState::WaitingForFinalArrow
    );


    if (
        FinalArrowSettleDelay <= 0.0f
        ||
        !GetWorld()
    )
    {
        HandleFinalArrowSettled();

        return;
    }


    GetWorldTimerManager().SetTimer(
        FinalArrowSettleTimerHandle,
        this,
        &AArcheryRoundManager::HandleFinalArrowSettled,
        FinalArrowSettleDelay,
        false
    );
}


void AArcheryRoundManager::HandleFinalArrowSettled()
{
    CompleteCurrentRound();
}


// =============================================================
// COMPLETE ROUND
// =============================================================

void AArcheryRoundManager::CompleteCurrentRound()
{
    if (
        RoundManagerState
            !=
            EArcheryRoundManagerState::RoundActive
        &&
        RoundManagerState
            !=
            EArcheryRoundManagerState::WaitingForFinalArrow
    )
    {
        return;
    }


    StopRoundTimer();


    SetActorTickEnabled(
        false
    );


    const int32 CompletedRoundNumber =
        GetCurrentRoundNumber();


    const int32 CompletedRoundScore =
        IsValid(GameManager)
        ?
        GameManager->GetRoundScore()
        :
        0;


    const int32 TotalScore =
        IsValid(GameManager)
        ?
        GameManager->GetTotalScore()
        :
        0;


    const bool bFinalRound =
        CurrentRoundIndex
        >=
        Rounds.Num() - 1;


    SetRoundManagerState(
        EArcheryRoundManagerState::BetweenRounds
    );


    OnRoundFinished.Broadcast(
        CompletedRoundNumber,
        CompletedRoundScore,
        TotalScore
    );


    if (
        !bFinalRound
        ||
        !bSkipRoundCelebrationOnFinalRound
    )
    {
        PlayRoundCompleteFeedback();
    }


    CleanupCompletedRound();


    ScheduleNextRound();
}


// =============================================================
// CLEANUP
// =============================================================

void AArcheryRoundManager::CleanupCompletedRound()
{
    if (bDestroyArrowsBetweenRounds)
    {
        DestroyAllRoundArrows();
    }


    if (
        bResetTargetBetweenRounds
        &&
        IsValid(Target)
    )
    {
        Target->ResetTarget();

        ResetTargetToRoundCenter();
    }
}


void AArcheryRoundManager::DestroyAllRoundArrows()
{
    if (!GetWorld())
    {
        return;
    }


    TArray<AActor*> ArrowActors;


    UGameplayStatics::GetAllActorsOfClass(
        this,
        AArcheryArrow::StaticClass(),
        ArrowActors
    );


    for (AActor* Actor : ArrowActors)
    {
        if (IsValid(Actor))
        {
            Actor->Destroy();
        }
    }
}


// =============================================================
// NEXT ROUND
// =============================================================

void AArcheryRoundManager::ScheduleNextRound()
{
    if (
        CurrentRoundIndex
        >=
        Rounds.Num() - 1
    )
    {
        FinishGame();

        return;
    }


    if (
        DelayBetweenRounds <= 0.0f
        ||
        !GetWorld()
    )
    {
        AdvanceToNextRound();

        return;
    }


    GetWorldTimerManager().SetTimer(
        NextRoundTimerHandle,
        this,
        &AArcheryRoundManager::AdvanceToNextRound,
        DelayBetweenRounds,
        false
    );
}


void AArcheryRoundManager::AdvanceToNextRound()
{
    if (
        RoundManagerState
        ==
        EArcheryRoundManagerState::GameComplete
    )
    {
        return;
    }


    ++CurrentRoundIndex;


    if (!HasValidCurrentRound())
    {
        FinishGame();

        return;
    }


    StartCurrentRound();
}


// =============================================================
// TIMER
// =============================================================

void AArcheryRoundManager::StartRoundTimer()
{
    StopRoundTimer();


    if (
        !GetWorld()
        ||
        !HasValidCurrentRound()
    )
    {
        return;
    }


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    if (!Settings.bUseTimer)
    {
        return;
    }


    GetWorldTimerManager().SetTimer(
        RoundTimerHandle,
        this,
        &AArcheryRoundManager::HandleRoundTimerTick,
        1.0f,
        true
    );


    OnRoundTimerChanged.Broadcast(
        TimeRemaining,
        Settings.TimeLimit
    );
}


void AArcheryRoundManager::StopRoundTimer()
{
    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(
            RoundTimerHandle
        );
    }
}


void AArcheryRoundManager::HandleRoundTimerTick()
{
    if (
        RoundManagerState
        !=
        EArcheryRoundManagerState::RoundActive
        ||
        !HasValidCurrentRound()
    )
    {
        StopRoundTimer();

        return;
    }


    TimeRemaining =
        FMath::Max(
            0.0f,
            TimeRemaining - 1.0f
        );


    const FArcheryRoundSettings&
        Settings =
            Rounds[CurrentRoundIndex];


    OnRoundTimerChanged.Broadcast(
        TimeRemaining,
        Settings.TimeLimit
    );


    if (TimeRemaining <= 0.0f)
    {
        HandleRoundTimerExpired();
    }
}


void AArcheryRoundManager::HandleRoundTimerExpired()
{
    StopRoundTimer();


    if (
        RoundManagerState
        !=
        EArcheryRoundManagerState::RoundActive
    )
    {
        return;
    }


    if (IsValid(GameManager))
    {
        GameManager->LockCurrentRound();
    }


    bRoundCompletionRequested =
        true;


    BeginFinalArrowSettle();
}


// =============================================================
// FINISH GAME
// =============================================================

void AArcheryRoundManager::FinishGame()
{
    StopRoundTimer();


    SetActorTickEnabled(
        false
    );


    DestroyAllRoundArrows();


    if (IsValid(GameManager))
    {
        GameManager->MarkGameComplete();
    }


    SetRoundManagerState(
        EArcheryRoundManagerState::GameComplete
    );


    const int32 FinalScore =
        IsValid(GameManager)
        ?
        GameManager->GetTotalScore()
        :
        0;


    OnGameCompleted.Broadcast(
        FinalScore
    );


    PlayGameCompleteFeedback();


    if (
        !bAutoRestartAfterGameComplete
        ||
        !GetWorld()
    )
    {
        return;
    }


    if (GameCompleteRestartDelay <= 0.0f)
    {
        HandleAutomaticRestart();

        return;
    }


    GetWorldTimerManager().SetTimer(
        GameRestartTimerHandle,
        this,
        &AArcheryRoundManager::HandleAutomaticRestart,
        GameCompleteRestartDelay,
        false
    );
}


void AArcheryRoundManager::HandleAutomaticRestart()
{
    RestartGame();
}


// =============================================================
// ROUND CELEBRATION
// =============================================================

void AArcheryRoundManager::PlayRoundCompleteFeedback()
{
    const FVector SpawnLocation =
        GetCelebrationSpawnLocation();


    if (IsValid(RoundCompleteSound))
    {
        UGameplayStatics::PlaySoundAtLocation(
            this,
            RoundCompleteSound,
            SpawnLocation
        );
    }


    if (
        !bEnableCelebrationVFX
        ||
        !GetWorld()
        ||
        !IsValid(CelebrationMaterial)
    )
    {
        return;
    }


    TSubclassOf<AArcheryCelebrationVFX> ClassToSpawn =
        CelebrationVFXClass;


    if (!ClassToSpawn)
    {
        ClassToSpawn =
            AArcheryCelebrationVFX::StaticClass();
    }


    AArcheryCelebrationVFX* Effect =
        GetWorld()->SpawnActor<AArcheryCelebrationVFX>(
            ClassToSpawn,
            SpawnLocation,
            FRotator::ZeroRotator
        );


    if (IsValid(Effect))
    {
        Effect->InitializeCelebration(
            CelebrationMaterial,
            EArcheryCelebrationType::RoundComplete
        );
    }
}


// =============================================================
// GAME CELEBRATION
// =============================================================

void AArcheryRoundManager::PlayGameCompleteFeedback()
{
    const FVector SpawnLocation =
        GetCelebrationSpawnLocation();


    if (IsValid(GameCompleteSound))
    {
        UGameplayStatics::PlaySoundAtLocation(
            this,
            GameCompleteSound,
            SpawnLocation
        );
    }


    if (
        !bEnableCelebrationVFX
        ||
        !GetWorld()
        ||
        !IsValid(CelebrationMaterial)
    )
    {
        return;
    }


    TSubclassOf<AArcheryCelebrationVFX> ClassToSpawn =
        CelebrationVFXClass;


    if (!ClassToSpawn)
    {
        ClassToSpawn =
            AArcheryCelebrationVFX::StaticClass();
    }


    AArcheryCelebrationVFX* Effect =
        GetWorld()->SpawnActor<AArcheryCelebrationVFX>(
            ClassToSpawn,
            SpawnLocation,
            FRotator::ZeroRotator
        );


    if (IsValid(Effect))
    {
        Effect->InitializeCelebration(
            CelebrationMaterial,
            EArcheryCelebrationType::GameComplete
        );
    }
}


// =============================================================
// CAMERA-RELATIVE CELEBRATION POSITION
// =============================================================

FVector AArcheryRoundManager::GetCelebrationSpawnLocation() const
{
    APlayerCameraManager* CameraManager =
        UGameplayStatics::GetPlayerCameraManager(
            this,
            0
        );


    if (IsValid(CameraManager))
    {
        FVector CameraLocation;
        FRotator CameraRotation;


        CameraManager->GetCameraViewPoint(
            CameraLocation,
            CameraRotation
        );


        const FVector CameraForward =
            CameraRotation
            .Vector()
            .GetSafeNormal();


        return
            CameraLocation
            +
            CameraForward
            *
            CelebrationDistanceFromCamera
            +
            FVector::UpVector
            *
            CelebrationHeightOffset;
    }


    if (IsValid(Target))
    {
        return
            Target->GetActorLocation()
            +
            FVector::UpVector * 100.0f;
    }


    return
        GetActorLocation();
}


// =============================================================
// STATE
// =============================================================

void AArcheryRoundManager::SetRoundManagerState(
    EArcheryRoundManagerState NewState
)
{
    if (
        RoundManagerState
        ==
        NewState
    )
    {
        return;
    }


    RoundManagerState =
        NewState;


    OnRoundManagerStateChanged.Broadcast(
        RoundManagerState
    );
}


// =============================================================
// GETTERS
// =============================================================

int32 AArcheryRoundManager::GetCurrentRoundNumber() const
{
    return
        HasValidCurrentRound()
        ?
        CurrentRoundIndex + 1
        :
        0;
}


int32 AArcheryRoundManager::GetTotalRoundCount() const
{
    return
        Rounds.Num();
}


bool AArcheryRoundManager::HasValidCurrentRound() const
{
    return
        Rounds.IsValidIndex(
            CurrentRoundIndex
        );
}


FArcheryRoundSettings
AArcheryRoundManager::GetCurrentRoundSettings() const
{
    return
        HasValidCurrentRound()
        ?
        Rounds[CurrentRoundIndex]
        :
        FArcheryRoundSettings();
}


int32 AArcheryRoundManager::GetCurrentRoundArrowCount() const
{
    return
        HasValidCurrentRound()
        ?
        Rounds[CurrentRoundIndex].ArrowCount
        :
        0;
}


bool AArcheryRoundManager::IsCurrentRoundTimed() const
{
    return
        HasValidCurrentRound()
        &&
        Rounds[CurrentRoundIndex].bUseTimer;
}


float AArcheryRoundManager::GetCurrentRoundTimeLimit() const
{
    return
        HasValidCurrentRound()
        ?
        Rounds[CurrentRoundIndex].TimeLimit
        :
        0.0f;
}


float AArcheryRoundManager::GetTimeRemaining() const
{
    return
        TimeRemaining;
}


EArcheryTargetMovementMode
AArcheryRoundManager::GetCurrentTargetMovementMode() const
{
    return
        HasValidCurrentRound()
        ?
        Rounds[CurrentRoundIndex].MovementMode
        :
        EArcheryTargetMovementMode::Static;
}


float AArcheryRoundManager::GetCurrentTargetMovementSpeed() const
{
    return
        HasValidCurrentRound()
        ?
        Rounds[CurrentRoundIndex].MovementSpeed
        :
        0.0f;
}


bool AArcheryRoundManager::IsRoundActive() const
{
    return
        RoundManagerState
        ==
        EArcheryRoundManagerState::RoundActive;
}


bool AArcheryRoundManager::IsGameComplete() const
{
    return
        RoundManagerState
        ==
        EArcheryRoundManagerState::GameComplete;
}


EArcheryRoundManagerState
AArcheryRoundManager::GetRoundManagerState() const
{
    return
        RoundManagerState;
}


AArcheryGameManager*
AArcheryRoundManager::GetGameManager() const
{
    return
        GameManager.Get();
}