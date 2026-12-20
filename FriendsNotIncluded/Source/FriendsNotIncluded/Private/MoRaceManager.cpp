
#include "MoRacemanager.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

UMoRacemanager::UMoRacemanager()
{
    PrimaryComponentTick.bCanEverTick = false;
}

// Original slot-based winner registration

bool UMoRacemanager::RegisterWinner(int32 PlayerSlot)
{
    if (!HasRaceStarted || HasWinner)
    {
        return false;
    }

    if (PlayerSlot < 0 || PlayerSlot > 3)
    {
        return false;
    }

    HasWinner = true;
    WinnerSlot = PlayerSlot;

    return true;
}

// Independent actor-based winner registration

bool UMoRacemanager::RegisterRaceWinner(AActor* WinningActor)
{
    if (!HasRaceStarted || HasWinner)
    {
        return false;
    }

    if (!IsValid(WinningActor))
    {
        return false;
    }

    HasWinner = true;
    WinnerActor = WinningActor;

    return true;
}

// Countdown system

void UMoRacemanager::StartCountdown()
{
    if (IsCountdownRunning || HasRaceStarted || !GetWorld())
    {
        return;
    }

    IsCountdownRunning = true;
    CountdownValue = 3;

    OnCountdownUpdated.Broadcast(CountdownValue);

    GetWorld()->GetTimerManager().SetTimer(
        CountdownTimerHandle,
        this,
        &UMoRacemanager::UpdateCountdown,
        1.0f,
        true
    );
}

void UMoRacemanager::UpdateCountdown()
{
    CountdownValue--;

    if (CountdownValue <= 0)
    {
        CountdownValue = 0;

        GetWorld()->GetTimerManager().ClearTimer(
            CountdownTimerHandle
        );

        IsCountdownRunning = false;
        HasRaceStarted = true;

        OnCountdownUpdated.Broadcast(CountdownValue);
        OnRaceStarted.Broadcast();

        return;
    }

    OnCountdownUpdated.Broadcast(CountdownValue);
}
