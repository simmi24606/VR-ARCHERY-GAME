#include "Arrow/ArcheryStringHandle.h"

#include "Components/SphereComponent.h"


AArcheryStringHandle::AArcheryStringHandle()
{
    PrimaryActorTick.bCanEverTick = false;


    /*
     * =====================================================
     * GRAB SPHERE
     * =====================================================
     */

    GrabSphere =
        CreateDefaultSubobject<USphereComponent>(
            TEXT("GrabSphere")
        );


    SetRootComponent(
        GrabSphere
    );


    /*
     * Initial radius.
     *
     * This is only the default value.
     * BeginPlay() applies the editable
     * GrabRadius value.
     */
    GrabSphere->InitSphereRadius(
        7.0f
    );


    /*
     * The string handle is only used for
     * VR interaction detection.
     *
     * We do not want it physically blocking
     * the player or the bow.
     */
    GrabSphere->SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );


    /*
     * Use PhysicsActor because the VR Template
     * grab system commonly expects grabbable
     * objects to use this collision profile.
     */
    GrabSphere->SetCollisionProfileName(
        TEXT("PhysicsActor")
    );


    /*
     * We want the controller's grab trace / query
     * to be able to detect the sphere.
     */
    GrabSphere->SetGenerateOverlapEvents(
        true
    );
}


void AArcheryStringHandle::BeginPlay()
{
    Super::BeginPlay();


    /*
     * Apply the editable grab radius.
     */
    GrabSphere->SetSphereRadius(
        GrabRadius,
        true
    );


    /*
     * During early testing, keep the sphere visible.
     *
     * After the mechanic works:
     *
     * bShowGrabSphereInGame = false
     */
    GrabSphere->SetHiddenInGame(
        !bShowGrabSphereInGame
    );
}


bool AArcheryStringHandle::IsCurrentlyAttachedToHand() const
{
    /*
     * The VR Template grab system attaches
     * a grabbed object to the hand/controller.
     *
     * Therefore:
     *
     * AttachParent == nullptr
     *     means not currently attached.
     *
     * AttachParent != nullptr
     *     means attached to something.
     *
     * For Day 2 we treat that as:
     * "currently grabbed by the hand".
     */

    if (!IsValid(GetRootComponent()))
    {
        return false;
    }


    return
        GetRootComponent()->GetAttachParent()
        != nullptr;
}