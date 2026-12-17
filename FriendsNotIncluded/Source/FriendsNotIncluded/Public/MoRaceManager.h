#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MoRacemanager.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FRIENDSNOTINCLUDED_API UMoRacemanager : public UActorComponent
{
    GENERATED_BODY()

public:
    UMoRacemanager();

    // Checks if someone has already won
    UPROPERTY(BlueprintReadOnly, Category="Race")
    bool HasWinner = false;

    // Stores the winning player slot
    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 WinnerSlot = -1;

    // Attempts to register a winner
    UFUNCTION(BlueprintCallable, Category="Race")
    bool RegisterWinner(int32 PlayerSlot);
};
