#include "Arrow/ArcheryQuiver.h"

#include "Arrow/ArcheryArrow.h"
#include "Game/ArcheryGameManager.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"


// =============================================================
// CONSTRUCTOR
// =============================================================

AArcheryQuiver::AArcheryQuiver()
{
    PrimaryActorTick.bCanEverTick = true;


    Root =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("Root")
        );

    SetRootComponent(
        Root
    );


    QuiverMesh =
        CreateDefaultSubobject<UStaticMeshComponent>(
            TEXT("QuiverMesh")
        );

    QuiverMesh->SetupAttachment(
        Root
    );

    QuiverMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    QuiverMesh->SetGenerateOverlapEvents(
        false
    );

    QuiverMesh->SetSimulatePhysics(
        false
    );


    ArrowSpawnPoint =
        CreateDefaultSubobject<USceneComponent>(
            TEXT("ArrowSpawnPoint")
        );

    ArrowSpawnPoint->SetupAttachment(
        Root
    );
}


// =============================================================
// BEGIN PLAY
// =============================================================

void AArcheryQuiver::BeginPlay()
{
    Super::BeginPlay();


    FindGameManager();


    /*
     * Don't rely only on BeginPlay for subsequent rounds.
     *
     * Tick() also checks whether the new round needs
     * its first arrow.
     */
    if (
        bSpawnArrowAutomatically
        &&
        CanProvideAnotherArrow()
    )
    {
        SpawnNextArrow();
    }
}


// =============================================================
// TICK
// =============================================================

void AArcheryQuiver::Tick(
    float DeltaTime
)
{
    Super::Tick(
        DeltaTime
    );


    CheckCurrentArrow();


    UpdateRespawnTimer(
        DeltaTime
    );


    // =========================================================
    // ROUND TRANSITION FIX
    // =========================================================

    /*
     * This is important for Round 2, Round 3, etc.
     *
     * At the end of a round:
     *
     * CanFireArrow() = false
     *
     * so the quiver does not spawn anything.
     *
     * When the next round begins:
     *
     * CanFireArrow() becomes true again.
     *
     * If the quiver has no currently tracked arrow,
     * automatically provide the first arrow of that round.
     */
    if (
        bSpawnArrowAutomatically
        &&
        !IsValid(CurrentArrow.Get())
        &&
        !bWaitingForRespawn
        &&
        CanProvideAnotherArrow()
    )
    {
        SpawnNextArrow();
    }
}


// =============================================================
// FIND GAME MANAGER
// =============================================================

void AArcheryQuiver::FindGameManager()
{
    GameManager =
        Cast<AArcheryGameManager>(
            UGameplayStatics::GetActorOfClass(
                this,
                AArcheryGameManager::StaticClass()
            )
        );


    if (!IsValid(GameManager.Get()))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT(
                "ArcheryQuiver: GameManager not found."
            )
        );
    }
}


// =============================================================
// CAN PROVIDE
// =============================================================

bool AArcheryQuiver::CanProvideAnotherArrow() const
{
    if (!IsValid(GameManager.Get()))
    {
        return true;
    }


    return
        GameManager->CanFireArrow();
}


// =============================================================
// SPAWN
// =============================================================

void AArcheryQuiver::SpawnNextArrow()
{
    if (
        !ArrowClass
        ||
        !IsValid(ArrowSpawnPoint.Get())
        ||
        !GetWorld()
    )
    {
        return;
    }


    if (IsValid(CurrentArrow.Get()))
    {
        return;
    }


    if (!CanProvideAnotherArrow())
    {
        return;
    }


    FActorSpawnParameters SpawnParams;


    SpawnParams.Owner =
        this;


    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;


    CurrentArrow =
        GetWorld()->SpawnActor<AArcheryArrow>(
            ArrowClass,
            ArrowSpawnPoint->GetComponentTransform(),
            SpawnParams
        );


    if (!IsValid(CurrentArrow.Get()))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT(
                "ArcheryQuiver: Failed to spawn arrow."
            )
        );

        return;
    }


    CurrentArrow->SetActorTransform(
        ArrowSpawnPoint->GetComponentTransform(),
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );


    bWaitingForRespawn =
        false;


    RespawnTimer =
        0.0f;


    if (bDebugQuiver)
    {
        UE_LOG(
            LogTemp,
            Log,
            TEXT(
                "ArcheryQuiver: Arrow spawned | Remaining Shots=%d"
            ),
            IsValid(GameManager.Get())
                ?
                GameManager->GetArrowsRemaining()
                :
                -1
        );
    }
}


// =============================================================
// CHECK CURRENT ARROW
// =============================================================

void AArcheryQuiver::CheckCurrentArrow()
{
    if (!IsValid(CurrentArrow.Get()))
    {
        return;
    }


    const EArrowState State =
        CurrentArrow->GetArrowState();


    /*
     * IMPORTANT:
     *
     * Available
     * → don't replenish.
     *
     * Nocked
     * → don't replenish.
     *
     * Flying / Embedded
     * → previous arrow was actually fired.
     */
    if (
        State == EArrowState::Flying
        ||
        State == EArrowState::Embedded
    )
    {
        if (bDebugQuiver)
        {
            UE_LOG(
                LogTemp,
                Log,
                TEXT(
                    "ArcheryQuiver: Fired arrow detected."
                )
            );
        }


        ClearCurrentArrow();


        StartRespawnTimer();
    }
}


// =============================================================
// CLEAR CURRENT
// =============================================================

void AArcheryQuiver::ClearCurrentArrow()
{
    /*
     * Do not destroy the fired arrow.
     *
     * It must remain in the level / target.
     */
    CurrentArrow =
        nullptr;
}


// =============================================================
// START RESPAWN
// =============================================================

void AArcheryQuiver::StartRespawnTimer()
{
    if (bWaitingForRespawn)
    {
        return;
    }


    /*
     * If this was the last arrow of the current round,
     * GameManager will return false.
     *
     * We simply stop here.
     *
     * Tick() will later detect when Round 2 starts.
     */
    if (!CanProvideAnotherArrow())
    {
        return;
    }


    bWaitingForRespawn =
        true;


    RespawnTimer =
        RespawnDelay;
}


// =============================================================
// UPDATE RESPAWN
// =============================================================

void AArcheryQuiver::UpdateRespawnTimer(
    float DeltaTime
)
{
    if (!bWaitingForRespawn)
    {
        return;
    }


    if (!CanProvideAnotherArrow())
    {
        bWaitingForRespawn =
            false;


        RespawnTimer =
            0.0f;


        return;
    }


    RespawnTimer -=
        DeltaTime;


    if (RespawnTimer > 0.0f)
    {
        return;
    }


    bWaitingForRespawn =
        false;


    RespawnTimer =
        0.0f;


    SpawnNextArrow();
}


// =============================================================
// GET CURRENT
// =============================================================

AArcheryArrow*
AArcheryQuiver::GetCurrentArrow() const
{
    return CurrentArrow.Get();
}