#include "Bow/BowStringComponent.h"

#include "Components/PoseableMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

#include "Math/RotationMatrix.h"


UBowStringComponent::UBowStringComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


bool UBowStringComponent::InitializeBowString(
    UPoseableMeshComponent* InBowMesh,
    USceneComponent* InNockPoint,
    UStaticMeshComponent* InTopStringVisual,
    UStaticMeshComponent* InBottomStringVisual
)
{
    bInitialized = false;

    BowMesh =
        InBowMesh;

    NockPoint =
        InNockPoint;

    TopStringVisual =
        InTopStringVisual;

    BottomStringVisual =
        InBottomStringVisual;


    if (
        !IsValid(BowMesh.Get()) ||
        !IsValid(NockPoint.Get()) ||
        !IsValid(TopStringVisual.Get()) ||
        !IsValid(BottomStringVisual.Get())
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "BowStringComponent: One or more required components are invalid."
            )
        );

        return false;
    }


    if (
        BowMesh->GetBoneIndex(TopStringBone)
        ==
        INDEX_NONE
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "BowStringComponent: Bone '%s' was not found."
            ),
            *TopStringBone.ToString()
        );

        return false;
    }


    if (
        BowMesh->GetBoneIndex(BottomStringBone)
        ==
        INDEX_NONE
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "BowStringComponent: Bone '%s' was not found."
            ),
            *BottomStringBone.ToString()
        );

        return false;
    }


    TopStringVisual->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    TopStringVisual->SetGenerateOverlapEvents(
        false
    );

    TopStringVisual->SetCastShadow(
        false
    );


    BottomStringVisual->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    BottomStringVisual->SetGenerateOverlapEvents(
        false
    );

    BottomStringVisual->SetCastShadow(
        false
    );


    bInitialized =
        true;


    UpdateBowString();


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "BowStringComponent: Visual string initialized."
        )
    );


    return true;
}


void UBowStringComponent::UpdateBowString()
{
    if (
        !bInitialized ||
        !IsValid(BowMesh.Get()) ||
        !IsValid(NockPoint.Get())
    )
    {
        return;
    }


    const FVector TopWorld =
        BowMesh->GetBoneLocationByName(
            TopStringBone,
            EBoneSpaces::WorldSpace
        );


    const FVector BottomWorld =
        BowMesh->GetBoneLocationByName(
            BottomStringBone,
            EBoneSpaces::WorldSpace
        );


    /*
     * This is the common centre point for:
     *
     * visual string
     * gameplay StringHandle
     * arrow nocking
     */
    const FVector NockWorld =
        NockPoint->GetComponentLocation();


    UpdateStringSegment(
        TopStringVisual.Get(),
        TopWorld,
        NockWorld
    );


    UpdateStringSegment(
        BottomStringVisual.Get(),
        NockWorld,
        BottomWorld
    );
}


void UBowStringComponent::UpdateStringSegment(
    UStaticMeshComponent* Segment,
    const FVector& StartWorld,
    const FVector& EndWorld
)
{
    if (!IsValid(Segment))
    {
        return;
    }


    const FVector Difference =
        EndWorld -
        StartWorld;


    const float Length =
        Difference.Size();


    if (Length <= KINDA_SMALL_NUMBER)
    {
        Segment->SetVisibility(
            false
        );

        return;
    }


    Segment->SetVisibility(
        true
    );


    const FVector Direction =
        Difference.GetSafeNormal();


    const FVector MidPoint =
        (
            StartWorld +
            EndWorld
        )
        *
        0.5f;


    /*
     * Engine cylinder points along Z.
     */
    const FRotator Rotation =
        FRotationMatrix::MakeFromZ(
            Direction
        ).Rotator();


    const float ZScale =
        Length /
        FMath::Max(
            SourceCylinderLength,
            1.0f
        );


    Segment->SetWorldLocation(
        MidPoint
    );


    Segment->SetWorldRotation(
        Rotation
    );


    Segment->SetWorldScale3D(
        FVector(
            StringThicknessScale,
            StringThicknessScale,
            ZScale
        )
    );
}


bool UBowStringComponent::IsInitialized() const
{
    return bInitialized;
}