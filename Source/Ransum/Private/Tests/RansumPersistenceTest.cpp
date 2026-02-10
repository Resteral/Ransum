#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumPlayerState.h"
#include "RansumSkillComponent.h"
#include "RansumQuestComponent.h"
#include "RansumSaveGame.h"
#include "RansumGameMode.h"
#include "Kismet/GameplayStatics.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumPersistenceTest, "Ransum.Persistence.Integration", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumPersistenceTest::RunTest(const FString& Parameters)
{
    // Create PlayerState
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!World) return false;

    ARansumPlayerState* PS = World->SpawnActor<ARansumPlayerState>();
    if (!PS) return false;

    // --- Test Skill Saving ---
    if (PS->SkillComponent)
    {
        PS->SkillComponent->XP = 500;
        PS->SkillComponent->Level = 2;
        // Mock Skill Data? We need a real asset or constructed one. 
        // For simple test, we just check XP/Level basics which are POD.
        
        FSkillSaveData Saved = PS->SkillComponent->GetSaveData();
        TestEqual("XP Saved", Saved.XP, 500);
        TestEqual("Level Saved", Saved.Level, 2);
        
        // Modify and Load
        PS->SkillComponent->XP = 0;
        PS->SkillComponent->LoadSaveData(Saved);
        TestEqual("XP Loaded", PS->SkillComponent->XP, 500);
    }
    
    // --- Test Quest Saving ---
    if (PS->QuestComponent)
    {
        // Require Quest Data Asset to fully test structure.
        // Assuming empty state initially works.
        FQuestSaveData Saved = PS->QuestComponent->GetSaveData();
        TestEqual("Active Quests Empty", Saved.ActiveQuests.Num(), 0);
    }
    
    // --- Test PlayerState SaveProgress ---
    URansumSaveGame* SaveGame = NewObject<URansumSaveGame>();
    PS->AddMoney(1234);
    
    // Mock Player Name
    // PS->SetPlayerName("TestPlayer"); // Need Controller usually? 
    // GetPlayerName uses internal variable.
    
    PS->SaveProgress(SaveGame);
    
    // Verify SaveGame has data
    if (TestTrue("SaveGame has player data", SaveGame->SavedPlayers.Num() > 0))
    {
        // Find key (default "Unknown" or empty map iterator)
        for (auto& Pair : SaveGame->SavedPlayers)
        {
            TestEqual("Money Saved", Pair.Value.Money, 1234);
        }
    }
    
    // Cleanup
    World->DestroyWorld(false);
    return true;
}

#endif
