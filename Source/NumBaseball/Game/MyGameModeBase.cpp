#include "Game/MyGameModeBase.h"
#include "Player/MyPlayerState.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetArrayLibrary.h"
#include "Player/MyPlayerController.h"

AMyGameModeBase::AMyGameModeBase()
{
}

void AMyGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	
	GenerateRandomNumbers();
}


void AMyGameModeBase::GenerateRandomNumbers()
{
	SecretNumbers.Empty();

	TArray<int32> Candidates = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };

	
	for (int32 i = Candidates.Num() - 1; i > 0; i--)
	{
		int32 RandomIndex = FMath::RandRange(0, i);
		Candidates.Swap(i, RandomIndex);
	}

	
	for (int32 i = 0; i < 3; i++)
	{
		SecretNumbers.Add(Candidates[i]);
	}

	
	UE_LOG(LogTemp, Warning, TEXT("[Server] Secret Answer Generated: %d %d %d"), 
		SecretNumbers[0], SecretNumbers[1], SecretNumbers[2]);
}


bool AMyGameModeBase::IsValidInput(const FString& Input, FString& OutErrorMessage)
{
	
	if (Input.Len() != 3)
	{
		OutErrorMessage = TEXT("3자리 숫자를 입력하셔야 합니다!");
		return false;
	}

	
	if (!Input.IsNumeric())
	{
		OutErrorMessage = TEXT("숫자만 입력해 주세요!");
		return false;
	}

	
	if (Input.Contains(TEXT("0")))
	{
		OutErrorMessage = TEXT("1부터 9까지의 숫자만 사용 가능합니다!");
		return false;
	}

	
	if (Input[0] == Input[1] || Input[1] == Input[2] || Input[0] == Input[2])
	{
		OutErrorMessage = TEXT("중복되지 않은 숫자를 입력해 주세요!");
		return false;
	}

	return true; 
}


FString AMyGameModeBase::CheckAnswer(APlayerController* Player, const FString& Input)
{
	if (!Player) return TEXT("");

	AMyPlayerState* PS = Player->GetPlayerState<AMyPlayerState>();
	if (!PS) return TEXT("");

	
	if (PS->GetCurrentAttempts() >= PS->GetMaxAttempts())
	{
		return TEXT("이미 모든 기회를 소진하셨습니다!");
	}

	
	PS->AddAttempt();

	int32 Strike = 0;
	int32 Ball = 0;

	
	TArray<int32> GuessNumbers;
	for (int32 i = 0; i < 3; i++)
	{
		GuessNumbers.Add(FCString::Atoi(*Input.Mid(i, 1)));
	}

	
	for (int32 i = 0; i < 3; i++)
	{
		if (GuessNumbers[i] == SecretNumbers[i])
		{
			Strike++;
		}
		else if (SecretNumbers.Contains(GuessNumbers[i]))
		{
			Ball++;
		}
	}


	FString ResultStr;
	if (Strike == 0 && Ball == 0)
	{
		ResultStr = TEXT("OUT");
	}
	else
	{
		ResultStr = FString::Printf(TEXT("%dS %dB"), Strike, Ball);
	}

	
	CheckGameState(Player, Strike);

	return ResultStr;
}


void AMyGameModeBase::CheckGameState(APlayerController* Player, int32 StrikeCount)
{
	
	if (StrikeCount == 3)
	{
		AMyPlayerState* PS = Player ? Player->GetPlayerState<AMyPlayerState>() : nullptr;
		FString WinnerName = PS ? PS->GetPlayerName() : TEXT("Someone");
		FString AnnounceMsg = FString::Printf(TEXT("🎉 %s 님이 정답을 맞춰 승리했습니다!"), *WinnerName);

		
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (AMyPlayerController* MyPC = Cast<AMyPlayerController>(It->Get()))
			{
				MyPC->Multicast_ShowGameResult(AnnounceMsg);
			}
		}

		ResetGame();
		return;
	}

	
	bool bAllPlayersExhausted = true;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC)
		{
			AMyPlayerState* PS = PC->GetPlayerState<AMyPlayerState>();
			if (PS && PS->GetCurrentAttempts() < PS->GetMaxAttempts())
			{
				bAllPlayersExhausted = false;
				break;
			}
		}
	}

	if (bAllPlayersExhausted)
	{
		FString AnnounceMsg = TEXT("모든 플레이어가 기회를 소진하여 무승부입니다!");

		// 모든 플레이어에게 무승부 공지 전달
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (AMyPlayerController* MyPC = Cast<AMyPlayerController>(It->Get()))
			{
				MyPC->Multicast_ShowGameResult(AnnounceMsg);
			}
		}

		ResetGame();
	}
}


void AMyGameModeBase::ResetGame()
{
	UE_LOG(LogTemp, Warning, TEXT("[Game Reset] Resetting player attempts and generating new answer..."));

	
	GenerateRandomNumbers();

	
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC)
		{
			AMyPlayerState* PS = PC->GetPlayerState<AMyPlayerState>();
			if (PS)
			{
				PS->ResetAttempts();
			}
		}
	}
}