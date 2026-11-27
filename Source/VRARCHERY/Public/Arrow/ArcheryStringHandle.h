#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArcheryStringHandle.generated.h"

class USphereComponent;


/**
 * Small grabbable helper Actor used as the
 * physical VR interaction point for the bowstring.
 *
 * The actual UE VR Template GrabComponent will
 * be added later in BP_ArcheryStringHandle.
 */
UCLASS()
class VRARCHERY_API AArcheryStringHandle : public AActor
{
    GENERATED_BODY()

public:

    AArcheryStringHandle();


    /**
     * Returns true when this Actor is currently
     * attached to another component.
     *
     * In our Day 2 architecture, the VR Template
     * grab system attaches the grabbed Actor
     * to the motion-controller hand.
     */
    UFUNCTION(
        BlueprintPure,
        Category="Archery|String"
    )
    bool IsCurrentlyAttachedToHand() const;


    /**
     * Returns the root grab sphere.
     */
    UFUNCTION(
        BlueprintPure,
        Category="Archery|String"
    )
    USphereComponent* GetGrabSphere() const
    {
        return GrabSphere;
    }


public:

    /**
     * Small collision sphere used by the
     * VR Template GrabComponent.
     *
     * The Blueprint child will place the
     * template GrabComponent under this sphere.
     */
    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category="Archery|String"
    )
    TObjectPtr<USphereComponent> GrabSphere;


protected:

    virtual void BeginPlay() override;


    /**
     * Default physical radius of the string
     * grab point.
     *
     * Unreal units are centimeters.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|String",
        meta=(ClampMin="2.0", ClampMax="20.0")
    )
    float GrabRadius = 7.0f;


    /**
     * Keep this true while testing so the
     * sphere can be seen in the game.
     *
     * Turn it off after the string interaction
     * is confirmed.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Archery|String|Debug"
    )
    bool bShowGrabSphereInGame = true;
};