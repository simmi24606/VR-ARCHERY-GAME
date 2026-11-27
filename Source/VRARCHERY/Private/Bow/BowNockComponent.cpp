#include "Bow/BowNockComponent.h"

#include "GameFramework/Actor.h"


UBowNockComponent::UBowNockComponent()
{
    /*
     * The nock zone does not need Tick.
     *
     * It works entirely using collision
     * overlap events.
     */
    PrimaryComponentTick.bCanEverTick = false;


    /*
     * Beginner-friendly nocking radius.
     *
     * Unreal units are centimeters,
     * therefore:
     *
     * 12.0 = 12 cm
     *
     * This can later be adjusted from
     * BP_ArcheryBow.
     */
    InitSphereRadius(12.0f);


    /*
     * This zone is only used for overlap queries.
     *
     * It should not physically push the arrow
     * or block the player's controller.
     */
    SetCollisionEnabled(
        ECollisionEnabled::QueryOnly
    );


    /*
     * Start by ignoring everything.
     */
    SetCollisionResponseToAllChannels(
        ECR_Ignore
    );


    /*
     * The UE VR Template commonly uses
     * physics-style collision for grabbable
     * objects, so we allow overlap detection
     * with PhysicsBody.
     */
    SetCollisionResponseToChannel(
        ECC_PhysicsBody,
        ECR_Overlap
    );


    /*
     * Also support WorldDynamic so the system
     * remains usable if the arrow collision
     * configuration is later changed.
     */
    SetCollisionResponseToChannel(
        ECC_WorldDynamic,
        ECR_Overlap
    );


    /*
     * Required so Unreal generates
     * BeginOverlap / EndOverlap events.
     */
    SetGenerateOverlapEvents(true);


    /*
     * The nock zone is a gameplay helper,
     * not something the player should see.
     *
     * The sphere can still be visualized
     * inside the editor when selected.
     */
    SetHiddenInGame(true);
}


void UBowNockComponent::BeginPlay()
{
    Super::BeginPlay();


    /*
     * Bind the overlap delegates.
     *
     * Whenever another collision component enters
     * our sphere, HandleBeginOverlap() is called.
     */
    OnComponentBeginOverlap.AddDynamic(
        this,
        &UBowNockComponent::HandleBeginOverlap
    );


    /*
     * Likewise, clear the candidate when
     * that Actor leaves the sphere.
     */
    OnComponentEndOverlap.AddDynamic(
        this,
        &UBowNockComponent::HandleEndOverlap
    );
}


void UBowNockComponent::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComponent,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    /*
     * Ignore invalid Actors.
     */
    if (!IsValid(OtherActor))
    {
        return;
    }


    /*
     * Ignore our own owning bow Actor.
     *
     * Otherwise parts of the bow itself could
     * potentially become candidates.
     */
    if (OtherActor == GetOwner())
    {
        return;
    }


    /*
     * Make sure an actual component generated
     * the overlap.
     */
    if (!IsValid(OtherComponent))
    {
        return;
    }


    /*
     * For now, identify arrows using an Actor Tag.
     *
     * When we create AArcheryArrow next,
     * its constructor will add:
     *
     * Tags.AddUnique(TEXT("ArcheryArrow"));
     */
    if (bRequireArrowTag)
    {
        if (!OtherActor->ActorHasTag(
                RequiredArrowTag
            ))
        {
            return;
        }
    }


    /*
     * A valid arrow has entered the nock zone.
     */
    CandidateActor = OtherActor;


    UE_LOG(
        LogTemp,
        Log,
        TEXT(
            "BowNockComponent: Candidate arrow detected: %s"
        ),
        *OtherActor->GetName()
    );
}


void UBowNockComponent::HandleEndOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComponent,
    int32 OtherBodyIndex
)
{
    /*
     * Nothing to clear.
     */
    if (!CandidateActor.IsValid())
    {
        return;
    }


    /*
     * Only clear the candidate if the Actor
     * leaving the sphere is the same Actor
     * we previously stored.
     */
    if (OtherActor == CandidateActor.Get())
    {
        UE_LOG(
            LogTemp,
            Log,
            TEXT(
                "BowNockComponent: Candidate arrow left the nock zone."
            )
        );


        CandidateActor.Reset();
    }
}


AActor* UBowNockComponent::GetCandidateActor() const
{
    /*
     * Get() safely returns nullptr if the
     * weak pointer is no longer valid.
     */
    return CandidateActor.Get();
}


bool UBowNockComponent::HasCandidate() const
{
    return CandidateActor.IsValid();
}


void UBowNockComponent::ClearCandidate()
{
    CandidateActor.Reset();
}