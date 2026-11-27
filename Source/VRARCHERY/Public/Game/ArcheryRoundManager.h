#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

#include "ArcheryRoundManager.generated.h"


class AArcheryGameManager;
class AArcheryTarget;
class AArcheryCelebrationVFX;

class UMaterialInterface;
class USoundBase;


// =============================================================
// TARGET MOVEMENT
// =============================================================

UENUM(BlueprintType)
enum class EArcheryTargetMovementMode : uint8
{
    Static
        UMETA(DisplayName = "Static"),

    Horizontal
        UMETA(DisplayName = "Horizontal"),

    Vertical
        UMETA(DisplayName = "Vertical"),

    HorizontalVertical
        UMETA(DisplayName = "Horizontal + Vertical")
};


// =============================================================
// ROUND SETTINGS
// =============================================================

USTRUCT(BlueprintType)
struct FArcheryRoundSettings
{
    GENERATED_BODY()


public:

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round"
    )
    FText RoundName;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Arrows",
        meta = (
            ClampMin = "1",
            UIMin = "1",
            UIMax = "50"
        )
    )
    int32 ArrowCount =
        5;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Timer"
    )
    bool bUseTimer =
        false;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Timer",
        meta = (
            EditCondition = "bUseTimer",
            EditConditionHides,
            ClampMin = "1.0"
        )
    )
    float TimeLimit =
        60.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Target"
    )
    FVector TargetLocationOffset =
        FVector::ZeroVector;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Target|Movement"
    )
    EArcheryTargetMovementMode MovementMode =
        EArcheryTargetMovementMode::Static;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Target|Movement",
        meta = (
            EditCondition = "MovementMode != EArcheryTargetMovementMode::Static",
            EditConditionHides,
            ClampMin = "0.0"
        )
    )
    float MovementSpeed =
        40.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Target|Movement",
        meta = (
            EditCondition = "MovementMode == EArcheryTargetMovementMode::Horizontal || MovementMode == EArcheryTargetMovementMode::HorizontalVertical",
            EditConditionHides,
            ClampMin = "0.0"
        )
    )
    float HorizontalMoveDistance =
        100.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Round|Target|Movement",
        meta = (
            EditCondition = "MovementMode == EArcheryTargetMovementMode::Vertical || MovementMode == EArcheryTargetMovementMode::HorizontalVertical",
            EditConditionHides,
            ClampMin = "0.0"
        )
    )
    float VerticalMoveDistance =
        50.0f;
};


// =============================================================
// ROUND MANAGER STATE
// =============================================================

UENUM(BlueprintType)
enum class EArcheryRoundManagerState : uint8
{
    Waiting
        UMETA(DisplayName = "Waiting"),

    RoundActive
        UMETA(DisplayName = "Round Active"),

    WaitingForFinalArrow
        UMETA(DisplayName = "Waiting For Final Arrow"),

    BetweenRounds
        UMETA(DisplayName = "Between Rounds"),

    GameComplete
        UMETA(DisplayName = "Game Complete")
};


// =============================================================
// EVENTS
// =============================================================

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnArcheryRoundStarted,
    int32,
    RoundNumber,
    FArcheryRoundSettings,
    RoundSettings
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
    FOnArcheryRoundFinished,
    int32,
    RoundNumber,
    int32,
    RoundScore,
    int32,
    TotalScore
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnArcheryRoundTimerChanged,
    float,
    TimeRemaining,
    float,
    TimeLimit
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnArcheryRoundManagerStateChanged,
    EArcheryRoundManagerState,
    NewState
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnArcheryGameCompleted,
    int32,
    FinalScore
);


DECLARE_DYNAMIC_MULTICAST_DELEGATE(
    FOnArcheryGameRestarted
);


// =============================================================
// ROUND MANAGER
// =============================================================

UCLASS()
class VRARCHERY_API AArcheryRoundManager : public AActor
{
    GENERATED_BODY()


public:

    AArcheryRoundManager();


    virtual void Tick(
        float DeltaTime
    ) override;


protected:

    virtual void BeginPlay() override;


    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;


public:

    // =========================================================
    // ROUNDS
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds"
    )
    TArray<FArcheryRoundSettings> Rounds;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds"
    )
    bool bStartFirstRoundAutomatically =
        true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds",
        meta = (
            ClampMin = "0.0"
        )
    )
    float DelayBetweenRounds =
        2.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds",
        meta = (
            ClampMin = "0.0"
        )
    )
    float FinalArrowSettleDelay =
        1.5f;


    // =========================================================
    // GAME COMPLETE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Game Complete"
    )
    bool bAutoRestartAfterGameComplete =
        true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Game Complete",
        meta = (
            EditCondition = "bAutoRestartAfterGameComplete",
            EditConditionHides,
            ClampMin = "0.0"
        )
    )
    float GameCompleteRestartDelay =
        5.0f;


    // =========================================================
    // CLEANUP
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds|Cleanup"
    )
    bool bDestroyArrowsBetweenRounds =
        true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Rounds|Cleanup"
    )
    bool bResetTargetBetweenRounds =
        true;


    // =========================================================
    // TARGET
    // =========================================================

    UPROPERTY(
        EditInstanceOnly,
        BlueprintReadWrite,
        Category = "Archery|Target"
    )
    TObjectPtr<AArcheryTarget> Target;


    // =========================================================
    // SCREEN CELEBRATION
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration"
    )
    bool bEnableCelebrationVFX =
        true;


    /*
     * M_ArcheryDust can be used initially.
     *
     * Must contain:
     *
     * Scalar Parameter:
     * Opacity
     *
     * Vector Parameter:
     * TintColor
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration"
    )
    TObjectPtr<UMaterialInterface> CelebrationMaterial;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration"
    )
    TSubclassOf<AArcheryCelebrationVFX> CelebrationVFXClass;


    /*
     * Distance from player's camera.
     *
     * 180 cm gives a large VR celebration while
     * keeping it comfortably away from the eyes.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Placement",
        meta = (
            ClampMin = "100.0",
            UIMin = "100.0",
            UIMax = "400.0"
        )
    )
    float CelebrationDistanceFromCamera =
        180.0f;


    /*
     * Optional height adjustment after moving forward
     * from the camera.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Placement"
    )
    float CelebrationHeightOffset =
        0.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration"
    )
    bool bSkipRoundCelebrationOnFinalRound =
        true;


    // =========================================================
    // CELEBRATION AUDIO
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Audio"
    )
    TObjectPtr<USoundBase> RoundCompleteSound;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Celebration|Audio"
    )
    TObjectPtr<USoundBase> GameCompleteSound;


    // =========================================================
    // EVENTS
    // =========================================================

    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryRoundStarted OnRoundStarted;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryRoundFinished OnRoundFinished;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryRoundTimerChanged OnRoundTimerChanged;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryRoundManagerStateChanged
        OnRoundManagerStateChanged;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryGameCompleted OnGameCompleted;


    UPROPERTY(
        BlueprintAssignable,
        Category = "Archery|Rounds|Events"
    )
    FOnArcheryGameRestarted OnGameRestarted;


    // =========================================================
    // GAME
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Game"
    )
    void StartGame();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Game"
    )
    void RestartGame();


    // =========================================================
    // ROUND CONTROL
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Rounds"
    )
    void StartCurrentRound();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Rounds"
    )
    void CompleteCurrentRound();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Rounds"
    )
    void AdvanceToNextRound();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Rounds"
    )
    void NotifyRoundArrowLimitReached();


    // =========================================================
    // TARGET
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Target"
    )
    void ApplyCurrentRoundTargetSettings();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Target"
    )
    void ResetTargetToRoundCenter();


    // =========================================================
    // CLEANUP
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Rounds|Cleanup"
    )
    void DestroyAllRoundArrows();


    // =========================================================
    // GETTERS
    // =========================================================

    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    int32 GetCurrentRoundNumber() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    int32 GetTotalRoundCount() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    bool HasValidCurrentRound() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    FArcheryRoundSettings GetCurrentRoundSettings() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    int32 GetCurrentRoundArrowCount() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    bool IsCurrentRoundTimed() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    float GetCurrentRoundTimeLimit() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    float GetTimeRemaining() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    EArcheryTargetMovementMode
        GetCurrentTargetMovementMode() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    float GetCurrentTargetMovementSpeed() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    bool IsRoundActive() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Game")
    bool IsGameComplete() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Rounds")
    EArcheryRoundManagerState
        GetRoundManagerState() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Game")
    AArcheryGameManager* GetGameManager() const;


private:

    // =========================================================
    // REFERENCES
    // =========================================================

    UPROPERTY()
    TObjectPtr<AArcheryGameManager> GameManager;


    // =========================================================
    // ROUND STATE
    // =========================================================

    int32 CurrentRoundIndex =
        INDEX_NONE;


    EArcheryRoundManagerState RoundManagerState =
        EArcheryRoundManagerState::Waiting;


    bool bRoundCompletionRequested =
        false;


    // =========================================================
    // TIMERS
    // =========================================================

    float TimeRemaining =
        0.0f;


    FTimerHandle RoundTimerHandle;

    FTimerHandle FinalArrowSettleTimerHandle;

    FTimerHandle NextRoundTimerHandle;

    FTimerHandle GameRestartTimerHandle;


    // =========================================================
    // TARGET
    // =========================================================

    FVector OriginalTargetLocation =
        FVector::ZeroVector;


    FVector CurrentRoundTargetCenter =
        FVector::ZeroVector;


    FVector TargetMovementRight =
        FVector::RightVector;


    FVector TargetMovementUp =
        FVector::UpVector;


    float TargetMovementPhase =
        0.0f;


    bool bTargetInitialTransformCaptured =
        false;


private:

    // =========================================================
    // SETUP
    // =========================================================

    void InitializeDefaultRounds();

    void FindGameManager();

    void FindTarget();

    void CaptureInitialTargetTransform();


    // =========================================================
    // STATE
    // =========================================================

    void SetRoundManagerState(
        EArcheryRoundManagerState NewState
    );


    // =========================================================
    // TIMER
    // =========================================================

    void StartRoundTimer();

    void StopRoundTimer();

    void HandleRoundTimerTick();

    void HandleRoundTimerExpired();


    // =========================================================
    // ROUND COMPLETION
    // =========================================================

    void BeginFinalArrowSettle();

    void HandleFinalArrowSettled();

    void ScheduleNextRound();

    void FinishGame();


    // =========================================================
    // RESTART
    // =========================================================

    void HandleAutomaticRestart();


    // =========================================================
    // TARGET MOVEMENT
    // =========================================================

    void UpdateTargetMovement(
        float DeltaTime
    );


    void ConfigureTargetTick();


    // =========================================================
    // CLEANUP
    // =========================================================

    void CleanupCompletedRound();


    // =========================================================
    // CELEBRATION
    // =========================================================

    void PlayRoundCompleteFeedback();

    void PlayGameCompleteFeedback();

    FVector GetCelebrationSpawnLocation() const;
};