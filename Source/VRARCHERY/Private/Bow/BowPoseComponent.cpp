#include "Bow/BowPoseComponent.h"

#include "Components/PoseableMeshComponent.h"


UBowPoseComponent::UBowPoseComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}


bool UBowPoseComponent::ValidateBone(
    const FName& BoneName
) const
{
    if (!IsValid(BowMesh.Get()))
    {
        return false;
    }

    if (
        BowMesh->GetBoneIndex(BoneName)
        ==
        INDEX_NONE
    )
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "BowPoseComponent: Required bone '%s' was not found."
            ),
            *BoneName.ToString()
        );

        return false;
    }

    return true;
}


bool UBowPoseComponent::InitializeBow(
    UPoseableMeshComponent* InBowMesh
)
{
    bInitialized = false;

    BowMesh = InBowMesh;

    if (!IsValid(BowMesh.Get()))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("BowPoseComponent: BowMesh is invalid.")
        );

        return false;
    }


    const bool bBonesValid =
        ValidateBone(TopCenterBone) &&
        ValidateBone(TopBBone) &&
        ValidateBone(TopABone) &&
        ValidateBone(BottomCenterBone) &&
        ValidateBone(BottomBBone) &&
        ValidateBone(BottomABone) &&
        ValidateBone(PullOriginBone);


    if (!bBonesValid)
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "BowPoseComponent: Initialization failed because "
                "one or more required bow bones are missing."
            )
        );

        return false;
    }


    RestTopCenterRotation =
        BowMesh->GetBoneRotationByName(
            TopCenterBone,
            EBoneSpaces::ComponentSpace
        );

    RestTopBRotation =
        BowMesh->GetBoneRotationByName(
            TopBBone,
            EBoneSpaces::ComponentSpace
        );

    RestTopARotation =
        BowMesh->GetBoneRotationByName(
            TopABone,
            EBoneSpaces::ComponentSpace
        );


    RestBottomCenterRotation =
        BowMesh->GetBoneRotationByName(
            BottomCenterBone,
            EBoneSpaces::ComponentSpace
        );

    RestBottomBRotation =
        BowMesh->GetBoneRotationByName(
            BottomBBone,
            EBoneSpaces::ComponentSpace
        );

    RestBottomARotation =
        BowMesh->GetBoneRotationByName(
            BottomABone,
            EBoneSpaces::ComponentSpace
        );


    /*
     * THIS is the real rest string/nock position.
     */
    RestPullLocationComponentSpace =
        BowMesh->GetBoneLocationByName(
            PullOriginBone,
            EBoneSpaces::ComponentSpace
        );


    bInitialized = true;


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "BowPoseComponent: Initialized. "
            "Pull bone = '%s', Rest=(%.2f, %.2f, %.2f)"
        ),
        *PullOriginBone.ToString(),
        RestPullLocationComponentSpace.X,
        RestPullLocationComponentSpace.Y,
        RestPullLocationComponentSpace.Z
    );


    return true;
}


FRotator UBowPoseComponent::InterpolateRotation(
    const FRotator& RestRotation,
    const FRotator& MaxDelta,
    const float DrawAlpha
) const
{
    const float Alpha =
        FMath::Clamp(
            DrawAlpha,
            0.0f,
            1.0f
        );


    const FQuat RestQuat =
        RestRotation.Quaternion();


    const FQuat TargetQuat =
        (
            RestRotation +
            MaxDelta
        ).Quaternion();


    return FQuat::Slerp(
        RestQuat,
        TargetQuat,
        Alpha
    ).Rotator();
}


void UBowPoseComponent::ApplyDrawPose(
    const float DrawAlpha,
    const FVector& PullWorldLocation
)
{
    if (
        !bInitialized ||
        !IsValid(BowMesh.Get())
    )
    {
        return;
    }


    BowMesh->SetBoneRotationByName(
        TopCenterBone,
        InterpolateRotation(
            RestTopCenterRotation,
            TopCenterMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        TopBBone,
        InterpolateRotation(
            RestTopBRotation,
            TopBMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        TopABone,
        InterpolateRotation(
            RestTopARotation,
            TopAMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        BottomCenterBone,
        InterpolateRotation(
            RestBottomCenterRotation,
            BottomCenterMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        BottomBBone,
        InterpolateRotation(
            RestBottomBRotation,
            BottomBMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        BottomABone,
        InterpolateRotation(
            RestBottomARotation,
            BottomAMaxRotation,
            DrawAlpha
        ),
        EBoneSpaces::ComponentSpace
    );


    /*
     * Move pull_Origion with the hand.
     */
    const FVector PullComponentSpace =
        BowMesh
        ->GetComponentTransform()
        .InverseTransformPosition(
            PullWorldLocation
        );


    BowMesh->SetBoneLocationByName(
        PullOriginBone,
        PullComponentSpace,
        EBoneSpaces::ComponentSpace
    );
}


void UBowPoseComponent::ResetPose()
{
    if (
        !bInitialized ||
        !IsValid(BowMesh.Get())
    )
    {
        return;
    }


    BowMesh->SetBoneRotationByName(
        TopCenterBone,
        RestTopCenterRotation,
        EBoneSpaces::ComponentSpace
    );

    BowMesh->SetBoneRotationByName(
        TopBBone,
        RestTopBRotation,
        EBoneSpaces::ComponentSpace
    );

    BowMesh->SetBoneRotationByName(
        TopABone,
        RestTopARotation,
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneRotationByName(
        BottomCenterBone,
        RestBottomCenterRotation,
        EBoneSpaces::ComponentSpace
    );

    BowMesh->SetBoneRotationByName(
        BottomBBone,
        RestBottomBRotation,
        EBoneSpaces::ComponentSpace
    );

    BowMesh->SetBoneRotationByName(
        BottomABone,
        RestBottomARotation,
        EBoneSpaces::ComponentSpace
    );


    BowMesh->SetBoneLocationByName(
        PullOriginBone,
        RestPullLocationComponentSpace,
        EBoneSpaces::ComponentSpace
    );
}


bool UBowPoseComponent::IsInitialized() const
{
    return bInitialized;
}


FVector UBowPoseComponent::GetRestPullLocationComponentSpace() const
{
    return RestPullLocationComponentSpace;
}