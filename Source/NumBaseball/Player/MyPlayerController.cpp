#include "MyPlayerController.h"
#include "MyPlayerState.h"
#include "Game/MyGameModeBase.h"

AMyPlayerController::AMyPlayerController()
{
}


void AMyPlayerController::Server_SubmitGuess_Implementation(const FString& Input)
{
    
    UE_LOG(LogTemp, Log, TEXT("[DEBUG] Server_SubmitGuess Called! Input = %s"), *Input);

  
    AMyGameModeBase* GM = GetWorld()->GetAuthGameMode<AMyGameModeBase>();
    if (!GM) 
    {
        UE_LOG(LogTemp, Error, TEXT("[DEBUG] GameMode is NULL on Server!"));
        return;
    }

   
    FString ErrorMsg;
    if (!GM->IsValidInput(Input, ErrorMsg))
    {
       
       Client_ReceiveSystemMessage(ErrorMsg);
       return;
    }

   
    FString ResultStr = GM->CheckAnswer(this, Input);

    
    AMyPlayerState* PS = GetPlayerState<AMyPlayerState>();
    int32 CurrentTries = PS ? PS->GetCurrentAttempts() : 0;
    int32 MaxTries = PS ? PS->GetMaxAttempts() : 3;
    FString PlayerName = PS ? PS->GetPlayerName() : TEXT("Player");

    
    Multicast_BroadcastChatResult(PlayerName, Input, ResultStr, CurrentTries, MaxTries);
}


void AMyPlayerController::Client_ReceiveSystemMessage_Implementation(const FString& Msg)
{
    UE_LOG(LogTemp, Warning, TEXT("[System Message] %s"), *Msg);
    OnReceiveSystemMessage(Msg);
}


void AMyPlayerController::Multicast_BroadcastChatResult_Implementation(
    const FString& PlayerName, const FString& Input, const FString& Result, int32 CurrentTries, int32 MaxTries)
{
    UE_LOG(LogTemp, Log, TEXT("[%s] (%d/%d) %s -> %s"), *PlayerName, CurrentTries, MaxTries, *Input, *Result);
    OnReceiveChatMessage(PlayerName, Input, Result, CurrentTries, MaxTries);
}


void AMyPlayerController::Multicast_ShowGameResult_Implementation(const FString& ResultMsg)
{
    UE_LOG(LogTemp, Warning, TEXT("[Game Result] %s"), *ResultMsg);
    OnShowGameResult(ResultMsg);
}