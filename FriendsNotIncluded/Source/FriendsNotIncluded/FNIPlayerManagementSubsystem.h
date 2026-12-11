// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FNIPlayerSlotData.h"
#include "FNIPlayerManagementSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerSlotsChanged);

/**
 * 
 */
UCLASS()
class FRIENDSNOTINCLUDED_API UFNIPlayerManagementSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	// Maximum number of local players
	static constexpr int32 MaxPlayers = 4;

	// Call whn Subsystem is created
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// Stores info for all player slots
	UPROPERTY(BlueprintReadOnly, Category = "Player Management")
	TArray<FNIPlayerSlotData> PlayerSlots;

	// Notifies listeners when player slot data changes
	UPROPERTY(BlueprintAssignable, Category = "Player Management")
	FOnPlayerSlotsChanged OnPlayerSlotsChanged;

	// Returns info about specific player slot
	UFUNCTION(BlueprintPure, Category = "Player Management")
	bool GetPlayerSlotData(int32 PlayerSlot, FNIPlayerSlotData& OutData) const;

	// Check if player slot is occupied
	UFUNCTION(BlueprintPure, Category = "Player Management")
	bool IsPlayerSlotConnected(int32 PlayerSlot) const;

	// Checks for any available player slots
	UFUNCTION(BlueprintPure, Category = "Player Management")
	bool HasFreePlayerSlot() const;

	// Creates Unreal Local Player and registers to available slot
	UFUNCTION(BlueprintCallable, Category = "Player Management")
	ULocalPlayer* CreateAndRegisterLocalPlayer(int32 ControllerID);

	UFUNCTION(BlueprintCallable, Category = "Player Management")
	void PrepareLocalPlayersForCharacterSelect();

	// Registers a Unreal Local Player
	int32 RegisterLocalPlayer(ULocalPlayer* InLocalPlayer);

	// Removes a Local Player
	bool UnregisterLocalPlayer(ULocalPlayer* InLocalPlayer);

	// Finds slot for Local Player
	int32 GetPlayerSlotForLocalPlayer(const ULocalPlayer* InLocalPlayer) const;

	// Returns true if ANOTHER connected player has already confirmed this character
	UFUNCTION(BlueprintPure, Category = "Player Management")
	bool IsCharacterTaken(FName CharacterID, int32 IgnoreSlot = -1) const;

	// Confirms a character for a slot. Fails if the slot isn't connected or the character is taken
	UFUNCTION(BlueprintCallable, Category = "Player Management")
	bool TryConfirmCharacter(int32 PlayerSlot, FName CharacterID);

	// Un-confirms a slot so the player can browse again
	UFUNCTION(BlueprintCallable, Category = "Player Management")
	void ClearConfirmedCharacter(int32 PlayerSlot);

	// Blueprint-friendly version of GetPlayerSlotForLocalPlayer (-1 if none)
	UFUNCTION(BlueprintPure, Category = "Player Management")
	int32 GetPlayerSlotForController(APlayerController* Controller) const;
};
