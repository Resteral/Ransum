#include "RansumMainMenu.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void URansumMainMenu::HostGame()
{
    // Open Map as Listen Server
    UGameplayStatics::OpenLevel(this, FName("ThirdPersonMap"), true, TEXT("listen"));
    UE_LOG(LogTemp, Log, TEXT("Hosting Game..."));
}

void URansumMainMenu::JoinGame(FString IPAddress)
{
    if (IPAddress.IsEmpty())
    {
        IPAddress = TEXT("127.0.0.1"); // Default to local
    }

    UGameplayStatics::OpenLevel(this, FName(*IPAddress));
    UE_LOG(LogTemp, Log, TEXT("Joining Game at %s..."), *IPAddress);
}

void URansumMainMenu::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
