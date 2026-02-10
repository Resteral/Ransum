#include "RansumBobber.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "RansumCharacter.h"

ARansumBobber::ARansumBobber()
{
	PrimaryActorTick.bCanEverTick = true; // Tick for water buoyancy if needed
    bReplicates = true;
    bIsFloating = false;
    bHasFish = false;

    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
    CollisionComp->InitSphereRadius(10.0f);
    CollisionComp->OnComponentHit.AddDynamic(this, &ARansumBobber::OnHit);
    CollisionComp->SetCollisionProfileName(TEXT("Projectile"));
    RootComponent = CollisionComp;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
    ProjectileMovement->UpdatedComponent = CollisionComp;
    ProjectileMovement->InitialSpeed = 1000.f;
    ProjectileMovement->MaxSpeed = 1000.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->bShouldBounce = true;
}

void ARansumBobber::BeginPlay()
{
	Super::BeginPlay();
}

void ARansumBobber::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumBobber, bIsFloating);
    DOREPLIFETIME(ARansumBobber, bHasFish);
}

void ARansumBobber::Initialize(ARansumCharacter* Fisher)
{
    OwningFisher = Fisher;
    // Set lifespan or other init logic
}

void ARansumBobber::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    // If hit water? Unreal doesn't have "Water" primitive by default unless WaterPlugin.
    // Assuming for now: Hit WorldStatic (Ground/Water Plane).
    // If it's the "Water" plane, stop and float.
    
    // Simple Check: Z < specific height? Or Tag?
    // Let's assume we just stop on first bounce for prototype.
    if (!bIsFloating)
    {
        bIsFloating = true;
        ProjectileMovement->StopMovementImmediately();
        ProjectileMovement->ProjectileGravityScale = 0.0f; // Float
        
        // Start waiting for fish
        if (HasAuthority())
        {
            float WaitTime = FMath::RandRange(2.0f, 5.0f);
            GetWorldTimerManager().SetTimer(TimerHandle_Bite, this, &ARansumBobber::CheckBite, WaitTime, false);
        }
    }
}

void ARansumBobber::CheckBite()
{
    if (HasAuthority())
    {
        bHasFish = true;
        Multicast_OnBite();
        
        // Auto-escape if not reeled in?
        // SetTimer(Escape, 2.0f...);
    }
}

void ARansumBobber::Multicast_OnBite_Implementation()
{
    // Visual: Shake bobber
    if (MeshComp)
    {
        MeshComp->SetRelativeLocation(FVector(0, 0, -10)); // Dip
        // In real game, play animation or particle
    }
}
