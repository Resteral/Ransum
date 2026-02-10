#include "RansumDeathWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "RansumGameMode.h"

void URansumDeathWidget::Respawn()
{
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumGameMode* GM = Cast<ARansumGameMode>(UGameplayStatics::GetGameMode(this)))
        {
            GM->RequestRespawn(PC);
        }
        
        // Close Widget
        RemoveFromParent();
        PC->SetShowMouseCursor(false);
        PC->SetInputMode(FInputModeGameOnly());
    }
}
