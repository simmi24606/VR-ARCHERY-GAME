#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "ArcheryArrow.generated.h"

class UBoxComponent;
class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class USceneComponent;
class UPrimitiveComponent;
class AArcheryTarget;


UENUM(BlueprintType)
enum class EArrowState : uint8
{
    Available UMETA(DisplayName = "Available"),
    Nocked UMETA(DisplayName = "Nocked"),
    Flying UMETA(DisplayName = "Flying"),
    Embedded UMETA(DisplayName = "Embedded")
};


UCLASS()
class VRARCHERY_API AArcheryArrow : public AActor
{
    GENERATED_BODY()

public:

    AArcheryArrow();

    virtual void Tick(float DeltaTime) override;


    // =========================================================
    // NOCKING
    // =========================================================

    UFUNCTION(BlueprintCallable, Category = "Archery|Arrow")
    void NockTo(USceneComponent* BowNockPoint);


    UFUNCTION(BlueprintCallable, Category = "Archery|Arrow")
    void DetachFromBow();


    // =========================================================
    // FLIGHT
    // =========================================================

    UFUNCTION(BlueprintCallable, Category = "Archery|Arrow")
    void Launch(
        const FVector& Direction,
        float Speed
    );


    // =========================================================
    // RESET
    // =========================================================

    UFUNCTION(BlueprintCallable, Category = "Archery|Arrow")
    void ResetArrow();


    // =========================================================
    // STATE
    // =========================================================

    UFUNCTION(BlueprintPure, Category = "Archery|Arrow")
    EArrowState GetArrowState() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Arrow")
    bool IsFlying() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Arrow")
    bool IsNocked() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Arrow")
    FVector GetArrowNockWorldLocation() const;


    UFUNCTION(BlueprintPure, Category = "Archery|Arrow")
    FVector GetArrowTipWorldLocation() const;


public:

    // =========================================================
    // ROOT / VR GRAB
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Arrow|Components"
    )
    TObjectPtr<UBoxComponent> GrabCollision;


    // =========================================================
    // VISUAL MESH
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Arrow|Components"
    )
    TObjectPtr<UStaticMeshComponent> ArrowMesh;


    // =========================================================
    // PHYSICAL TIP MARKER
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Arrow|Components"
    )
    TObjectPtr<USphereComponent> TipMarker;


    // =========================================================
    // REAR / NOCK MARKER
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Arrow|Components"
    )
    TObjectPtr<USphereComponent> ArrowNockPoint;


    // =========================================================
    // PROJECTILE
    // =========================================================

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category = "Archery|Arrow|Components"
    )
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;


protected:

    virtual void BeginPlay() override;


    // =========================================================
    // SIZE
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Setup",
        meta = (ClampMin = "20.0", ClampMax = "200.0")
    )
    float ArrowLength = 93.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Setup"
    )
    float GrabCollisionThickness = 2.5f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Setup"
    )
    float MarkerRadius = 2.0f;


    /**
     * Fine visual correction only.
     *
     * Leave at zero initially.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Setup"
    )
    FVector TipMarkerOffset = FVector::ZeroVector;


    /**
     * Fine correction of rear nocking point.
     *
     * Normally leave zero.
     */
    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Setup"
    )
    FVector RearNockOffset = FVector::ZeroVector;


    // =========================================================
    // COLLISION
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Collision"
    )
    float TipSweepRadius = 1.5f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Collision"
    )
    TEnumAsByte<ECollisionChannel> TipTraceChannel =
        ECC_Visibility;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Debug"
    )
    bool bDrawTipSweepDebug = false;


    // =========================================================
    // FLIGHT
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Flight"
    )
    float MinimumAllowedLaunchSpeed = 100.0f;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Flight"
    )
    float ArrowGravityScale = 1.0f;


    // =========================================================
    // IMPACT
    // =========================================================

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Impact"
    )
    bool bEmbedOnImpact = true;


    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category = "Archery|Arrow|Impact"
    )
    float EmbedDepth = 2.0f;


private:

    EArrowState ArrowState =
        EArrowState::Available;


    bool bHasRegisteredImpact =
        false;


    FVector PreviousTipWorldLocation =
        FVector::ZeroVector;


    bool bPreviousTipValid =
        false;


private:

    void UpdateArrowLayout();

    void ApplyStateSettings(EArrowState NewState);

    void StopProjectile();

    void AlignArrowToDirection(
        const FVector& Direction
    );

    FVector GetArrowForwardWorld() const;

    void UpdateTipSweep();


    bool PerformTipSweep(
        const FVector& Start,
        const FVector& End,
        FHitResult& OutHit
    ) const;


    void ProcessArrowImpact(
        const FHitResult& Hit
    );


    void EmbedArrow(
        UPrimitiveComponent* HitComponent,
        const FHitResult& Hit
    );
};