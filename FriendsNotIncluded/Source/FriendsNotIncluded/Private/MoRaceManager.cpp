
#include "MoRacemanager.h"
#include "Engine/World.h"

UMoRacemanager::UMoRacemanager()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UMoRacemanager::RegisterWinner(int32 PlayerSlot)
{
    // Prevent winning before the race starts
    if (!HasRaceStarted)
    {
        return false;
    }

    // Stop multiple players from winning
    if (HasWinner)
    {
        return false;
    }

    // Check that the player slot is valid
    if (PlayerSlot < 0 || PlayerSlot > 3)
    {
        return false;
    }

    // Save the winner
    HasWinner = true;
    WinnerSlot = PlayerSlot;

    return true;
}

void UMoRacemanager::StartCountdown()
{
    // Prevent the countdown from starting twice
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

