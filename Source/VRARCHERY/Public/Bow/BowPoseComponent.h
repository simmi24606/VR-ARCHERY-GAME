#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BowPoseComponent.generated.h"

class UPoseableMeshComponent;

UCLASS(
    ClassGroup=(Archery),
    meta=(BlueprintSpawnableComponent)
)
class VRARCHERY_API UBowPoseComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    UBowPoseComponent();

    UFUNCTION(BlueprintCallable, Category="Archery|Bow Pose")
    bool InitializeBow(
        UPoseableMeshComponent* InBowMesh
    );

    UFUNCTION(BlueprintCallable, Category="Archery|Bow Pose")
    void ApplyDrawPose(
        float DrawAlpha,
        const FVector& PullWorldLocation
    );

    UFUNCTION(BlueprintCallable, Category="Archery|Bow Pose")
    void ResetPose();

    UFUNCTION(BlueprintPure, Category="Archery|Bow Pose")
    bool IsInitialized() const;

    UFUNCTION(BlueprintPure, Category="Archery|Bow Pose")
    FVector GetRestPullLocationComponentSpace() const;


public:

    // =========================================================
    // BONE NAMES
    // =========================================================

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName TopCenterBone = TEXT("TopCenter");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName TopBBone = TEXT("Top_B");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName TopABone = TEXT("Top_A");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName BottomCenterBone = TEXT("BotCenter");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName BottomBBone = TEXT("Bot_B");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName BottomABone = TEXT("Bot_A");

    /*
     * IMPORTANT:
     * This is the exact spelling from your bow skeleton.
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bones")
    FName PullOriginBone = TEXT("pull_Origion");


    // =========================================================
    // TOP BEND
    // =========================================================

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Top")
    FRotator TopCenterMaxRotation = FRotator(4.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Top")
    FRotator TopBMaxRotation = FRotator(7.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Top")
    FRotator TopAMaxRotation = FRotator(12.0f, 0.0f, 0.0f);


    // =========================================================
    // BOTTOM BEND
    // =========================================================

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bottom")
    FRotator BottomCenterMaxRotation = FRotator(-4.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bottom")
    FRotator BottomBMaxRotation = FRotator(-7.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow Pose|Bottom")
    FRotator BottomAMaxRotation = FRotator(-12.0f, 0.0f, 0.0f);


private:

    UPROPERTY()
    TObjectPtr<UPoseableMeshComponent> BowMesh;


    bool bInitialized = false;


    FRotator RestTopCenterRotation;
    FRotator RestTopBRotation;
    FRotator RestTopARotation;

    FRotator RestBottomCenterRotation;
    FRotator RestBottomBRotation;
    FRotator RestBottomARotation;

    FVector RestPullLocationComponentSpace =
        FVector::ZeroVector;


private:

    bool ValidateBone(
        const FName& BoneName
    ) const;

    FRotator InterpolateRotation(
        const FRotator& RestRotation,
        const FRotator& MaxDelta,
        float DrawAlpha
    ) const;
};