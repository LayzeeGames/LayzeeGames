#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "MoRacemanager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FMoCountdownUpdated, int32, CountdownValue);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMoRaceStarted);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FRIENDSNOTINCLUDED_API UMoRacemanager : public UActorComponent
{
    GENERATED_BODY()

public:

    UMoRacemanager();

    // Winner system

    UPROPERTY(BlueprintReadOnly, Category="Race")
    bool HasWinner = false;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 WinnerSlot = -1;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    AActor* WinnerActor = nullptr;

    UFUNCTION(BlueprintCallable, Category="Race")
    bool RegisterWinner(int32 PlayerSlot);

    UFUNCTION(BlueprintCallable, Category="Race")
    bool RegisterRaceWinner(AActor* WinningActor);

    // Countdown system

    UPROPERTY(BlueprintReadOnly, Category="Race")
    int32 CountdownValue = 3;

    UPROPERTY(BlueprintReadOnly, Category="Race")
    bool HasRaceStarted = false;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FMoCountdownUpdated OnCountdownUpdated;

    UPROPERTY(BlueprintAssignable, Category="Race")
    FMoRaceStarted OnRaceStarted;

    UFUNCTION(BlueprintCallable, Category="Race")
    void StartCountdown();

private:

    FTimerHandle CountdownTimerHandle;

    bool IsCountdownRunning = false;

    void UpdateCountdown();
};
