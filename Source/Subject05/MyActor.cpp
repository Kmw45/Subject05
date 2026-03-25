#include "MyActor.h"

AMyActor::AMyActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		EnableInput(PC);
		if (InputComponent)
		{
			InputComponent->BindAction("Move", IE_Pressed, this, &AMyActor::Move);
			InputComponent->BindAction("Turn", IE_Pressed, this, &AMyActor::Turn);
			InputComponent->BindAction("Random", IE_Pressed, this, &AMyActor::Random);
		}
	}
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsRandomTickerActive)
	{
		if (RandomStepCount < 10)
		{
			int32 RandomValue = FMath::RandRange(0, 1);
			if (RandomValue == 0) Move();
			else Turn();

			RandomStepCount++;
		}
		else
		{
			bIsRandomTickerActive = false;
			RandomStepCount = 0;
		}
	}
}

void AMyActor::Move()
{
	FVector NewLocation = GetActorLocation() + FVector(100.0f, 0.0f, 0.0f);
	SetActorLocation(NewLocation);
	PrintLog();
}

void AMyActor::Turn()
{
	FRotator NewRotation = GetActorRotation() + FRotator(0.0f, 45.0f, 0.0f);
	SetActorRotation(NewRotation);
	PrintLog();
}

void AMyActor::Random()
{
	if (!bIsRandomTickerActive)
	{
		bIsRandomTickerActive = true;
		RandomStepCount = 0;
	}
}

void AMyActor::PrintLog()
{
	FVector Loc = GetActorLocation();
	FString Message = FString::Printf(TEXT("Now : %s"), *Loc.ToString());

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, Message);
	}

	UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);
}