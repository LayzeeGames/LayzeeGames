// Fill out your copyright notice in the Description page of Project Settings.


#include "FNIGameViewportClient.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "FNIPlayerManagementSubsystem.h"

bool UFNIGameViewportClient::InputKey(const FInputKeyEventArgs& EventArgs)
{
	// TEMPORARY: Detect all pressed inputs
	if (EventArgs.Event == IE_Pressed)
	{
		const int32 DeviceId = EventArgs.InputDevice.IsValid()
			? EventArgs.InputDevice.GetId()
			: INDEX_NONE;

		UE_LOG(LogTemp, Warning,
			TEXT("RAW INPUT | Key: %s | Controller ID: %d | Device ID: %d | Is Gamepad: %s"),
			*EventArgs.Key.GetFName().ToString(),
			EventArgs.ControllerId,
			DeviceId,
			EventArgs.IsGamepad() ? TEXT("YES") : TEXT("NO")
		);
	}

	// Only detect gamepad button presses
	if (EventArgs.IsGamepad() && EventArgs.Key == EKeys::Gamepad_FaceButton_Bottom && EventArgs.Event == IE_Pressed)
	{
		UE_LOG(
			LogTemp,
			Log,
			TEXT("PLAYER JOIN | Key: %s | Controller ID: %d"),
			*EventArgs.Key.GetFName().ToString(),
			EventArgs.ControllerId
		);

		UGameInstance* GameInstanceRef = GetGameInstance();

		if (!IsValid(GameInstanceRef))
		{
			return Super::InputKey(EventArgs);
		}

		// Get player management subsystem
		UFNIPlayerManagementSubsystem* PlayerSubsystem = GameInstanceRef->GetSubsystem<UFNIPlayerManagementSubsystem>();

		if (!IsValid(PlayerSubsystem))
		{
			// Allow Unreal to process the input normally
			return Super::InputKey(EventArgs);
		}

		// Check if controller has a local player
		ULocalPlayer* LocalPlayer = nullptr;

		if (EventArgs.InputDevice.IsValid())
		{
			LocalPlayer = GameInstanceRef->FindLocalPlayerFromDeviceId(EventArgs.InputDevice);
		}

		// Fall back to Legacy Controller ID
		if (!LocalPlayer && EventArgs.ControllerId != INDEX_NONE)
		{
			LocalPlayer = GameInstanceRef->FindLocalPlayerFromControllerId(EventArgs.ControllerId);
		}

		const int32 InputDeviceId = EventArgs.InputDevice.IsValid()
			? EventArgs.InputDevice.GetId()
			: INDEX_NONE;

		UE_LOG(LogTemp, Warning,
			TEXT("INPUT DEVICE DIAGNOSTIC | Event Controller ID: %d | Input Device ID: %d | LocalPlayer: %s | LocalPlayer Controller ID: %d"),
			EventArgs.ControllerId,
			InputDeviceId,
			*GetNameSafe(LocalPlayer),
			IsValid(LocalPlayer) ? LocalPlayer->GetControllerId() : INDEX_NONE
		);

		// Check if player has already joined
		if (LocalPlayer)
		{
			const int32 ExistingSlot = PlayerSubsystem->GetPlayerSlotForLocalPlayer(LocalPlayer);

			FNIPlayerSlotData SlotData;

			const bool bFoundSlot = ExistingSlot != INDEX_NONE && PlayerSubsystem->GetPlayerSlotData(ExistingSlot, SlotData);

			UE_LOG(LogTemp, Warning,
				TEXT("Join State | Controller: %d | LocalPlayer: %s | Slot: %d | Found: %s | Connected: %s | Reserved LocalPlayer: %s"),
				EventArgs.ControllerId,
				*GetNameSafe(LocalPlayer),
				ExistingSlot,
				bFoundSlot ? TEXT("YES") : TEXT("NO"),
				(bFoundSlot && SlotData.bIsConnected) ? TEXT("YES") : TEXT("NO"),
				bFoundSlot ? *GetNameSafe(SlotData.LocalPlayer) : TEXT("NONE")
			);

			// Register the existing local player
			const int32 PlayerSlot = PlayerSubsystem->RegisterLocalPlayer(LocalPlayer);

			if (PlayerSlot == INDEX_NONE)
			{
				UE_LOG(
					LogTemp,
					Warning,
					TEXT("Failed to register existing local player")
				);

				return Super::InputKey(EventArgs);
			}

			UE_LOG(
				LogTemp,
				Log,
				TEXT("Existing local player joined slot %d"),
				PlayerSlot
			);

			if (PlayerSlot != INDEX_NONE)
			{
				UE_LOG(LogTemp, Warning,
					TEXT("Join Successful | LocalPlayer: %s | Address: %p | Slot: %d"),
					*GetNameSafe(LocalPlayer),
					LocalPlayer,
					PlayerSlot
				);
			}
			else
			{
				UE_LOG(LogTemp, Error,
					TEXT("Join Failed | LocalPlayer: %s"),
					*GetNameSafe(LocalPlayer)
				);
			}

		}
		else
		{
			// Create new local player if one doesn't exist
			ULocalPlayer* NewLocalPlayer = PlayerSubsystem->CreateAndRegisterLocalPlayer(EventArgs.ControllerId);

			if (!IsValid(NewLocalPlayer))
			{
				UE_LOG(
					LogTemp,
					Warning,
					TEXT("Failed to create local player for controller %d"),
					EventArgs.ControllerId
				);
			}
			else
			{
				const int32 PlayerSlot = PlayerSubsystem->GetPlayerSlotForLocalPlayer(NewLocalPlayer);

				UE_LOG(
					LogTemp,
					Log,
					TEXT("New Controller joined player slot %d"),
					PlayerSlot
				);
			}

		}

	}

	return Super::InputKey(EventArgs);
}