#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryGameManager.generated.h"


class AArcheryRoundManager;


// =============================================================
// GAME / ROUND STATE
// =============================================================

UENUM(BlueprintType)
enum class EArcheryRoundState : uint8
{
    Waiting
        UMETA(DisplayName = "Waiting"),

    Playing
        UMETA(DisplayName = "Playing"),

    RoundComplete
        UMETA(DisplayName = "Round Complete"),

    GameComplete
        UMETA(DisplayName = "Game Complete")
};


// =============================================================
// EVENTS
// =============================================================

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnArcheryScoreChanged,
    int32,
    NewScore,
    int32,
    AddedScore
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnArcheryRoundScoreChanged,
    int32,
    RoundScore,
    int32,
    AddedScore
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnArcheryArrowCountChanged,
    int32,
    ArrowsRemaining,
    int32,
    ArrowsFired
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnArcheryRoundStateChanged,
    EArcheryRoundState,
    NewState
);


// =============================================================
// GAME MANAGER
// =============================================================

UCLASS()
class VRARCHERY_API AArcheryGameManager : public AActor
{
    GENERATED_BODY()


public:

    AArcheryGameManager();


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // ROUND MANAGER
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Game"
    )
    void SetRoundManager(
        AArcheryRoundManager* InRoundManager
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Game"
    )
    AArcheryRoundManager* GetRoundManager() const;


    // =========================================================
    // GAME RESET
    // =========================================================

    /*
     * Resets ALL game-level runtime values.
     *
     * Total Score = 0
     * Round Score = 0
     * Arrows = 0
     * State = Waiting
     *
     * ArcheryRoundManager then starts Round 1.
     */
    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Game"
    )
    void ResetGame();


    // =========================================================
    // ROUND CONTROL
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Round"
    )
    void StartRoundWithArrowCount(
        int32 ArrowCount
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Round"
    )
    void LockCurrentRound();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Game"
    )
    void MarkGameComplete();


    /*
     * Legacy / fallback start.
     */
    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Round"
    )
    void StartRound();


    // =========================================================
    // GAMEPLAY
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Round"
    )
    bool RegisterArrowFired();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Score"
    )
    void RegisterScore(
        int32 ScoreToAdd
    );


    // =========================================================
    // SCORE
    // =========================================================

    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Score"
    )
    int32 GetTotalScore() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Score"
    )
    int32 GetRoundScore() const;


    // =========================================================
    // ARROWS
    // =========================================================

    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    int32 GetArrowsFired() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    int32 GetArrowsRemaining() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    int32 GetMaximumArrows() const;


    // =========================================================
    // STATE
    // =========================================================

    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    bool CanFireArrow() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    bool IsRoundComplete() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Game"
    )
    bool IsGameComplete() const;


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Round"
    )
    EArcheryRoundState GetRoundState() const;


    // =========================================================
    // EVENTS
    // =========================================================

    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Events"
    )
    FOnArcheryScoreChanged OnScoreChanged;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Events"
    )
    FOnArcheryRoundScoreChanged OnRoundScoreChanged;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Events"
    )
    FOnArcheryArrowCountChanged OnArrowCountChanged;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Events"
    )
    FOnArcheryRoundStateChanged OnRoundStateChanged;


protected:

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Round",
        meta = (
            ClampMin = "1",
            UIMin = "1"
        )
    )
    int32 DefaultArrowCount = 10;


    /*
     * Keep FALSE when using ArcheryRoundManager.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Round"
    )
    bool bStartRoundAutomatically = false;


private:

    // =========================================================
    // REFERENCES
    // =========================================================

    UPROPERTY()
    TObjectPtr<AArcheryRoundManager> RoundManager;


    // =========================================================
    // SCORE
    // =========================================================

    int32 TotalScore = 0;

    int32 RoundScore = 0;


    // =========================================================
    // ARROWS
    // =========================================================

    int32 ArrowsFired = 0;

    int32 ArrowsRemaining = 0;

    int32 MaximumArrows = 0;


    // =========================================================
    // STATE
    // =========================================================

    EArcheryRoundState RoundState =
        EArcheryRoundState::Waiting;


private:

    void SetRoundState(
        EArcheryRoundState NewState
    );


    void BroadcastCurrentValues();
};