#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Game/ArcheryGameManager.h"
#include "Game/ArcheryRoundManager.h"

#include "ArcheryScoreboard.generated.h"


class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

class USoundBase;
class UNiagaraSystem;


UCLASS()
class VRARCHERY_API AArcheryScoreboard : public AActor
{
    GENERATED_BODY()


public:

    AArcheryScoreboard();


protected:

    virtual void BeginPlay() override;

    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;


public:

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<USceneComponent> Root;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UStaticMeshComponent> BackgroundMesh;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> TitleText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> RoundText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> RoundScoreText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> TotalScoreText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> ArrowsText;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Components"
    )
    TObjectPtr<UTextRenderComponent> TimerText;


    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Runtime"
    )
    TObjectPtr<AArcheryGameManager> GameManager;


    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Scoreboard|Runtime"
    )
    TObjectPtr<AArcheryRoundManager> RoundManager;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoreboard|SFX"
    )
    TObjectPtr<USoundBase> RoundCompleteSound;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Scoreboard|VFX"
    )
    TObjectPtr<UNiagaraSystem> RoundCompleteVFX;


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Scoreboard"
    )
    void RefreshScoreboard();


private:

    UFUNCTION()
    void HandleTotalScoreChanged(
        int32 NewScore,
        int32 AddedScore
    );


    UFUNCTION()
    void HandleRoundScoreChanged(
        int32 NewRoundScore,
        int32 AddedScore
    );


    UFUNCTION()
    void HandleArrowCountChanged(
        int32 ArrowsRemaining,
        int32 ArrowsFired
    );


    UFUNCTION()
    void HandleGameRoundStateChanged(
        EArcheryRoundState NewState
    );


    UFUNCTION()
    void HandleRoundStarted(
        int32 RoundNumber,
        FArcheryRoundSettings RoundSettings
    );


    UFUNCTION()
    void HandleRoundFinished(
        int32 RoundNumber,
        int32 RoundScore,
        int32 TotalScore
    );


    UFUNCTION()
    void HandleRoundTimerChanged(
        float TimeRemaining,
        float TimeLimit
    );


    UFUNCTION()
    void HandleRoundManagerStateChanged(
        EArcheryRoundManagerState NewState
    );


    UFUNCTION()
    void HandleGameCompleted(
        int32 FinalScore
    );


    UFUNCTION()
    void HandleGameRestarted();


private:

    void FindManagers();

    void BindManagerEvents();

    void UnbindManagerEvents();

    void UpdateNormalDisplay();

    void UpdateGameCompleteDisplay();

    void UpdateRoundText();

    void UpdateRoundScoreText();

    void UpdateTotalScoreText();

    void UpdateArrowsText();

    void UpdateTimerText();

    void PlayRoundCompleteEffects();
};