#include "RansumTaxiController.h"
#include "RansumVehicle.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "ChaosWheeledVehicleMovementComponent.h"

ARansumTaxiController::ARansumTaxiController()
{
    bIsDriving = false;
}

void ARansumTaxiController::DriveTo(FVector Dest)
{
    CurrentDestination = Dest;
    bIsDriving = true;

    // Get Path
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);
    if (NavSys)
    {
        CurrentPath = NavSys->FindPathToLocationSynchronously(this, GetPawn()->GetActorLocation(), Dest);
        if (CurrentPath && CurrentPath->PathPoints.Num() > 1)
        {
             // Start driving
        }
    }
}

void ARansumTaxiController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsDriving || !GetPawn()) return;

    ARansumVehicle* Vehicle = Cast<ARansumVehicle>(GetPawn());
    if (!Vehicle) return;

    UChaosWheeledVehicleMovementComponent* MoveComp = Cast<UChaosWheeledVehicleMovementComponent>(Vehicle->GetVehicleMovementComponent());
    if (!MoveComp) return;

    // Simple Steering Logic
    // Find next point in path
    if (CurrentPath && CurrentPath->PathPoints.Num() > 1)
    {
        FVector NextPoint = CurrentPath->PathPoints[1]; // Index 0 is current loc
        FVector Dir = (NextPoint - Vehicle->GetActorLocation()).GetSafeNormal();
        
        // Dot product to see if we need to steer
        FVector Forward = Vehicle->GetActorForwardVector();
        FVector Right = Vehicle->GetActorRightVector();
        
        float ForwardDot = FVector::DotProduct(Dir, Forward);
        float RightDot = FVector::DotProduct(Dir, Right);
        
        // Steer
        MoveComp->SetSteeringInput(RightDot); // Turn towards target
        
        // Throttle
        if (ForwardDot > 0)
        {
             MoveComp->SetThrottleInput(1.0f);
             MoveComp->SetBrakeInput(0.0f);
        }
        else
        {
             // Reverse or turn sharper? 
             MoveComp->SetThrottleInput(0.5f);
        }

        // Check if reached point
        if (FVector::Dist(Vehicle->GetActorLocation(), NextPoint) < 500.0f)
        {
            CurrentPath->PathPoints.RemoveAt(0); // Pop point
            if (CurrentPath->PathPoints.Num() < 1)
            {
                bIsDriving = false; // Arrived
                MoveComp->SetThrottleInput(0.0f);
                MoveComp->SetBrakeInput(1.0f);
            }
        }
    }
}
