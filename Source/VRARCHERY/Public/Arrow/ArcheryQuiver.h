#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryQuiver.generated.h"

class USceneComponent;
class UStaticMeshComponent;

class AArcheryArrow;
class AArcheryGameManager;


UCLASS()
class VRARCHERY_API AArcheryQuiver : public AActor
{
    GENERATED_BODY()


public:

    AArcheryQuiver();

    virtual void Tick(float DeltaTime) override;


protected:

    virtual void BeginPlay() override;


public:

    // =========================================================
    // COMPONENTS
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Quiver|Components"
    )
    TObjectPtr<USceneComponent> Root;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Quiver|Components"
    )
    TObjectPtr<UStaticMeshComponent> QuiverMesh;


    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Quiver|Components"
    )
    TObjectPtr<USceneComponent> ArrowSpawnPoint;


    // =========================================================
    // SETTINGS
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Quiver"
    )
    TSubclassOf<AArcheryArrow> ArrowClass;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Quiver",
        meta = (ClampMin = "0.0", ClampMax = "5.0")
    )
    float RespawnDelay = 0.35f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Quiver",
        meta = (ClampMin = "1.0", ClampMax = "100.0")
    )
    float TakenDistance = 25.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Quiver"
    )
    bool bSpawnArrowAutomatically = true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Quiver|Debug"
    )
    bool bDebugQuiver = false;


    // =========================================================
    // PUBLIC CONTROL
    // =========================================================

    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Quiver"
    )
    void SpawnNextArrow();


    UFUNCTION(
        BlueprintCallable,
        Category = "Archery|Quiver"
    )
    void ClearCurrentArrow();


    UFUNCTION(
        BlueprintPure,
        Category = "Archery|Quiver"
    )
    AArcheryArrow* GetCurrentArrow() const;


protected:

    // =========================================================
    // RUNTIME REFERENCES
    // =========================================================

    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Quiver|Runtime"
    )
    TObjectPtr<AArcheryArrow> CurrentArrow;


    UPROPERTY(
        VisibleInstanceOnly,
        BlueprintReadOnly,
        Category = "Archery|Quiver|Runtime"
    )
    TObjectPtr<AArcheryGameManager> GameManager;


private:

    bool bWaitingForRespawn = false;

    float RespawnTimer = 0.0f;


private:

    void FindGameManager();

    void CheckCurrentArrow();

    bool CanProvideAnotherArrow() const;

    void StartRespawnTimer();

    void UpdateRespawnTimer(float DeltaTime);
};