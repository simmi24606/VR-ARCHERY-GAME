#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BowStringComponent.generated.h"

class UPoseableMeshComponent;
class USceneComponent;
class UStaticMeshComponent;


UCLASS(
    ClassGroup=(Archery),
    meta=(BlueprintSpawnableComponent)
)
class VRARCHERY_API UBowStringComponent : public UActorComponent
{
    GENERATED_BODY()

public:

    UBowStringComponent();


    UFUNCTION(BlueprintCallable, Category="Archery|Bow String")
    bool InitializeBowString(
        UPoseableMeshComponent* InBowMesh,
        USceneComponent* InNockPoint,
        UStaticMeshComponent* InTopStringVisual,
        UStaticMeshComponent* InBottomStringVisual
    );


    UFUNCTION(BlueprintCallable, Category="Archery|Bow String")
    void UpdateBowString();


    UFUNCTION(BlueprintPure, Category="Archery|Bow String")
    bool IsInitialized() const;


public:

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow String|Bones")
    FName TopStringBone =
        TEXT("StringTop");


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Archery|Bow String|Bones")
    FName BottomStringBone =
        TEXT("StringBot");


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Bow String|Visual",
        meta=(ClampMin="0.001", ClampMax="0.05")
    )
    float StringThicknessScale =
        0.006f;


    /*
     * UE Basic Cylinder height = 100 UU.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|Bow String|Visual",
        meta=(ClampMin="1.0")
    )
    float SourceCylinderLength =
        100.0f;


private:

    UPROPERTY()
    TObjectPtr<UPoseableMeshComponent> BowMesh;


    UPROPERTY()
    TObjectPtr<USceneComponent> NockPoint;


    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> TopStringVisual;


    UPROPERTY()
    TObjectPtr<UStaticMeshComponent> BottomStringVisual;


    bool bInitialized = false;


private:

    void UpdateStringSegment(
        UStaticMeshComponent* Segment,
        const FVector& StartWorld,
        const FVector& EndWorld
    );
};