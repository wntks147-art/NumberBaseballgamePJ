#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

UCLASS()
class NUMBASEBALL_API AMyPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AMyPlayerController();

    
    UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Baseball|Network")
    void Server_SubmitGuess(const FString& Input);
    

   
    UFUNCTION(Client, Reliable)
    void Client_ReceiveSystemMessage(const FString& Msg);

    
    UFUNCTION(NetMulticast, Reliable)
    void Multicast_BroadcastChatResult(const FString& PlayerName, const FString& Input, const FString& Result, int32 CurrentTries, int32 MaxTries);

  
    UFUNCTION(NetMulticast, Reliable)
    void Multicast_ShowGameResult(const FString& ResultMsg);

   

    UFUNCTION(BlueprintImplementableEvent, Category = "Baseball|UI")
    void OnReceiveSystemMessage(const FString& Msg);

    UFUNCTION(BlueprintImplementableEvent, Category = "Baseball|UI")
    void OnReceiveChatMessage(const FString& PlayerName, const FString& Input, const FString& Result, int32 CurrentTries, int32 MaxTries);

    UFUNCTION(BlueprintImplementableEvent, Category = "Baseball|UI")
    void OnShowGameResult(const FString& ResultMsg);
};