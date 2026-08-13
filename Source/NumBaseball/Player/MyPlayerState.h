#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "MyPlayerState.generated.h" 

UCLASS()
class NUMBASEBALL_API AMyPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AMyPlayerState();

	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	
	void AddAttempt();

	
	void ResetAttempts();

	
	UFUNCTION(BlueprintPure, Category = "Baseball")
	int32 GetCurrentAttempts() const { return CurrentAttempts; }

	UFUNCTION(BlueprintPure, Category = "Baseball")
	int32 GetMaxAttempts() const { return MaxAttempts; }

protected:
	
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Baseball")
	int32 CurrentAttempts = 0;

	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Baseball")
	int32 MaxAttempts = 3;
};