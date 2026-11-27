#include "Game/ArcheryGameManager.h"

#include "Game/ArcheryRoundManager.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryGameManager::AArcheryGameManager()
{
    PrimaryActorTick.bCanEverTick = false;
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryGameManager::BeginPlay()
{
    Super::BeginPlay();


    ResetGame();


    if (bStartRoundAutomatically)
    {
        StartRound();
    }
}


// =============================================================
// SET ROUND MANAGER
// =============================================================

void AArcheryGameManager::SetRoundManager(
    AArcheryRoundManager* InRoundManager
)
{
    RoundManager =
        InRoundManager;
}


// =============================================================
// GET ROUND MANAGER
// =============================================================

AArcheryRoundManager*
AArcheryGameManager::GetRoundManager() const
{
    return
        RoundManager.Get();
}


// =============================================================
// RESET COMPLETE GAME
// =============================================================

void AArcheryGameManager::ResetGame()
{
    TotalScore =
        0;


    RoundScore =
        0;


    ArrowsFired =
        0;


    ArrowsRemaining =
        0;


    MaximumArrows =
        0;


    SetRoundState(
        EArcheryRoundState::Waiting
    );


    BroadcastCurrentValues();


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryGameManager: Game reset."
        )
    );
}


// =============================================================
// LEGACY START
// =============================================================

void AArcheryGameManager::StartRound()
{
    StartRoundWithArrowCount(
        DefaultArrowCount
    );
}


// =============================================================
// START ROUND
// =============================================================

void AArcheryGameManager::StartRoundWithArrowCount(
    int32 ArrowCount
)
{
    const int32 SafeArrowCount =
        FMath::Max(
            ArrowCount,
            1
        );


    // =========================================================
    // ONLY ROUND SCORE RESETS HERE
    // =========================================================

    RoundScore =
        0;


    ArrowsFired =
        0;


    MaximumArrows =
        SafeArrowCount;


    ArrowsRemaining =
        SafeArrowCount;


    SetRoundState(
        EArcheryRoundState::Playing
    );


    BroadcastCurrentValues();


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryGameManager: Round started | Arrows=%d | TotalScore=%d"
        ),
        MaximumArrows,
        TotalScore
    );
}


// =============================================================
// LOCK ROUND
// =============================================================

void AArcheryGameManager::LockCurrentRound()
{
    if (
        RoundState
        !=
        EArcheryRoundState::Playing
    )
    {
        return;
    }


    ArrowsRemaining =
        0;


    SetRoundState(
        EArcheryRoundState::RoundComplete
    );


    OnArrowCountChanged.Broadcast(
        ArrowsRemaining,
        ArrowsFired
    );
}


// =============================================================
// MARK GAME COMPLETE
// =============================================================

void AArcheryGameManager::MarkGameComplete()
{
    ArrowsRemaining =
        0;


    SetRoundState(
        EArcheryRoundState::GameComplete
    );


    OnArrowCountChanged.Broadcast(
        ArrowsRemaining,
        ArrowsFired
    );


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "ArcheryGameManager: GAME COMPLETE | Final Score=%d"
        ),
        TotalScore
    );
}


// =============================================================
// REGISTER ARROW FIRED
// =============================================================

bool AArcheryGameManager::RegisterArrowFired()
{
    if (
        RoundState
        !=
        EArcheryRoundState::Playing
    )
    {
        return false;
    }


    if (ArrowsRemaining <= 0)
    {
        return false;
    }


    ++ArrowsFired;


    ArrowsRemaining =
        FMath::Max(
            0,
            MaximumArrows - ArrowsFired
        );


    OnArrowCountChanged.Broadcast(
        ArrowsRemaining,
        ArrowsFired
    );


    if (ArrowsRemaining <= 0)
    {
        /*
         * Stop new shots immediately.
         *
         * RegisterScore() intentionally continues
         * accepting the final arrow's hit.
         */
        SetRoundState(
            EArcheryRoundState::RoundComplete
        );


        if (IsValid(RoundManager))
        {
            RoundManager
            ->NotifyRoundArrowLimitReached();
        }
    }


    return true;
}


// =============================================================
// SCORE
// =============================================================

void AArcheryGameManager::RegisterScore(
    int32 ScoreToAdd
)
{
    if (ScoreToAdd <= 0)
    {
        return;
    }


    /*
     * Allow score during RoundComplete because the
     * final arrow may still be travelling.
     *
     * Do NOT allow scoring after the whole game
     * has reached GameComplete.
     */
    if (
        RoundState
        ==
        EArcheryRoundState::GameComplete
    )
    {
        return;
    }


    RoundScore +=
        ScoreToAdd;


    TotalScore +=
        ScoreToAdd;


    OnRoundScoreChanged.Broadcast(
        RoundScore,
        ScoreToAdd
    );


    OnScoreChanged.Broadcast(
        TotalScore,
        ScoreToAdd
    );
}


// =============================================================
// GETTERS
// =============================================================

int32 AArcheryGameManager::GetTotalScore() const
{
    return
        TotalScore;
}


int32 AArcheryGameManager::GetRoundScore() const
{
    return
        RoundScore;
}


int32 AArcheryGameManager::GetArrowsFired() const
{
    return
        ArrowsFired;
}


int32 AArcheryGameManager::GetArrowsRemaining() const
{
    return
        ArrowsRemaining;
}


int32 AArcheryGameManager::GetMaximumArrows() const
{
    return
        MaximumArrows;
}


bool AArcheryGameManager::CanFireArrow() const
{
    return
        RoundState
        ==
        EArcheryRoundState::Playing
        &&
        ArrowsRemaining > 0;
}


bool AArcheryGameManager::IsRoundComplete() const
{
    return
        RoundState
        ==
        EArcheryRoundState::RoundComplete;
}


bool AArcheryGameManager::IsGameComplete() const
{
    return
        RoundState
        ==
        EArcheryRoundState::GameComplete;
}


EArcheryRoundState
AArcheryGameManager::GetRoundState() const
{
    return
        RoundState;
}


// =============================================================
// STATE
// =============================================================

void AArcheryGameManager::SetRoundState(
    EArcheryRoundState NewState
)
{
    if (
        RoundState
        ==
        NewState
    )
    {
        return;
    }


    RoundState =
        NewState;


    OnRoundStateChanged.Broadcast(
        RoundState
    );
}


// =============================================================
// BROADCAST VALUES
// =============================================================

void AArcheryGameManager::BroadcastCurrentValues()
{
    OnScoreChanged.Broadcast(
        TotalScore,
        0
    );


    OnRoundScoreChanged.Broadcast(
        RoundScore,
        0
    );


    OnArrowCountChanged.Broadcast(
        ArrowsRemaining,
        ArrowsFired
    );
}