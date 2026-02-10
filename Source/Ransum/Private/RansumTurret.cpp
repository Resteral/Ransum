#include "RansumTurret.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "RansumPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "RansumCharacter.h"

ARansumTurret::ARansumTurret()
{
	PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    RootComponent = MeshComp;

    TurretHeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
    TurretHeadMesh->SetupAttachment(MeshComp);

    SensingComp = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("SensingComp"));
    SensingComp->SightRadius = 1500.0f;
    SensingComp->SetPeripheralVisionAngle(180.0f); // 360 vision basically
}

void ARansumTurret::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumTurret, Health);
    DOREPLIFETIME(ARansumTurret, OwningPlayerState);
}

void ARansumTurret::BeginPlay()
{
	Super::BeginPlay();
	
    if (HasAuthority())
    {
        SensingComp->OnSeePawn.AddDynamic(this, &ARansumTurret::OnSeePawn);
    }
}

void ARansumTurret::OnSeePawn(APawn* SeenPawn)
{
    if (!HasAuthority() || !SeenPawn) return;
    if (CurrentTarget) return; // Already have target

    // Check Friend or Foe
    if (OwningPlayerState)
    {
        if (SeenPawn->GetPlayerState() == OwningPlayerState) return; // Don't shoot owner
    }

    CurrentTarget = SeenPawn;
    GetWorldTimerManager().SetTimer(FireTimer, this, &ARansumTurret::Fire, FireRate, true);
}

void ARansumTurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (HasAuthority() && CurrentTarget)
    {
        float Dist = GetDistanceTo(CurrentTarget);
        if (Dist > Range || CurrentTarget->IsHidden()) // Lost target
        {
            CurrentTarget = nullptr;
            GetWorldTimerManager().ClearTimer(FireTimer);
            return;
        }

        // Rotate Head
        FVector LookAt = CurrentTarget->GetActorLocation();
        FVector Start = TurretHeadMesh->GetComponentLocation();
        FRotator TargetRot = UKismetMathLibrary::FindLookAtRotation(Start, LookAt);
        
        // Interpolate
        FRotator NewRot = FMath::RInterpTo(TurretHeadMesh->GetComponentRotation(), TargetRot, DeltaTime, 10.0f);
        TurretHeadMesh->SetWorldRotation(FRotator(0, NewRot.Yaw, 0)); // Only Yaw? Or pitch too?
    }
}

void ARansumTurret::Fire()
{
    if (!CurrentTarget) return;

    FVector Start = TurretHeadMesh->GetComponentLocation();
    FVector End = CurrentTarget->GetActorLocation();
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            UGameplayStatics::ApplyDamage(HitActor, Damage, nullptr, this, UDamageType::StaticClass());
             // Play Sound/VFX multicast here
        }
    }
}

float ARansumTurret::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
    if (Health <= 0) return 0.0f;

    Health -= DamageAmount;
    if (Health <= 0)
    {
        Destroy(); // Boom
    }
    return DamageAmount;
}
