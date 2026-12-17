#include "MoRacemanager.h"

UMoRacemanager::UMoRacemanager()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UMoRacemanager::RegisterWinner(int32 PlayerSlot)
{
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
