#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

UCLASS()
class NUMBASEBALL_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameModeBase();

protected:
	virtual void BeginPlay() override;

public:
	
	void GenerateRandomNumbers();

	
	bool IsValidInput(const FString& Input, FString& OutErrorMessage);

	
	FString CheckAnswer(APlayerController* Player, const FString& Input);

	
	void CheckGameState(APlayerController* Player, int32 StrikeCount);

	UFUNCTION(BlueprintCallable, Category = "Baseball")
	void ResetGame();

protected:
	
	UPROPERTY(VisibleAnywhere, Category = "Baseball")
	TArray<int32> SecretNumbers;
};