#include "Player/MyPlayerState.h" 
#include "Net/UnrealNetwork.h"    

AMyPlayerState::AMyPlayerState()
{
	
	bReplicates = true;
	
	CurrentAttempts = 0;
	MaxAttempts = 3;
}

void AMyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	
	DOREPLIFETIME(AMyPlayerState, CurrentAttempts);
}

void AMyPlayerState::AddAttempt()
{
	
	if (HasAuthority())
	{
		CurrentAttempts++;
	}
}

void AMyPlayerState::ResetAttempts()
{
	if (HasAuthority())
	{
		CurrentAttempts = 0;
	}
}