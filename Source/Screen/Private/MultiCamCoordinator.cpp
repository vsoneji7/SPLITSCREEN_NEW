#include "MultiCamCoordinator.h"

#include "Split_GameMode.h"
#include "Net/UnrealNetwork.h"
#include "Engine/World.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/SceneCapture2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Camera/PlayerCameraManager.h"

AMultiCamCoordinator::AMultiCamCoordinator()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	bAlwaysRelevant = true;
}

void AMultiCamCoordinator::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMultiCamCoordinator, TargetPC_A);
	DOREPLIFETIME(AMultiCamCoordinator, TargetPC_B);
}

void AMultiCamCoordinator::SetTargetPCAandB()
{
	/*// if it is server, then set the player controller to TargetPC_A; if client, set to TargetPC_B
	if (HasAuthority())
	{
		if (UWorld* World = GetWorld())
		{
			if (APlayerController* PC = World->GetFirstPlayerController())
			{
				TargetPC_A = PC;
			}
		}
	}
	else
	{
		if (UWorld* World = GetWorld())
		{
			if (APlayerController* PC = World->GetFirstPlayerController())
			{
				TargetPC_B = PC;
			}
		}
	}*/
}

void AMultiCamCoordinator::BeginPlay()
{
	Super::BeginPlay();

	// get game mode, set myself as coordinator
	if (HasAuthority())
	{
		if (UWorld* World = GetWorld())
		{
			if (AGameModeBase* GM = World->GetAuthGameMode())
			{
				if (ASplit_GameMode* SGM = Cast<ASplit_GameMode>(GM))
				{
					SGM->SetCoordinator(this);
				}
			}
		}
	}
	
	CreateRenderTargets();
	EnsureCapturesSpawned();
	SetTargetPCAandB();
}

void AMultiCamCoordinator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	EnsureCapturesSpawned(); // in case BeginPlay order varies
	UpdateFromPC(TargetPC_A, CaptureA);
	UpdateFromPC(TargetPC_B, CaptureB);
}

void AMultiCamCoordinator::CreateRenderTargets()
{
	/*if (!RT_A)
	{
		RT_A = NewObject<UTextureRenderTarget2D>(this, TEXT("RT_PlayerA"));
		RT_A->InitCustomFormat(960, 1080, PF_B8G8R8A8, /*bForceLinearGamma=#1#false);
		RT_A->ClearColor = FLinearColor::Black;
		RT_A->TargetGamma = 2.2f;
		RT_A->UpdateResourceImmediate(true);
	}
	if (!RT_B)
	{
		RT_B = NewObject<UTextureRenderTarget2D>(this, TEXT("RT_PlayerB"));
		RT_B->InitCustomFormat(960, 1080, PF_B8G8R8A8, false);
		RT_B->ClearColor = FLinearColor::Black;
		RT_B->TargetGamma = 2.2f;
		RT_B->UpdateResourceImmediate(true);
	}*/
}

void AMultiCamCoordinator::EnsureCapturesSpawned()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!CaptureA && RT_A)
	{
		CaptureA = World->SpawnActor<ASceneCapture2D>();
		if (CaptureA)
		{
			USceneCaptureComponent2D* Comp = CaptureA->GetCaptureComponent2D();
			Comp->TextureTarget = RT_A;
			Comp->bCaptureEveryFrame = true;
			Comp->bCaptureOnMovement = true;
			Comp->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
			// Optional: quality/perf flags here (TAA, ShowFlags, etc.)
		}
	}
	if (!CaptureB && RT_B)
	{
		CaptureB = World->SpawnActor<ASceneCapture2D>();
		if (CaptureB)
		{
			USceneCaptureComponent2D* Comp = CaptureB->GetCaptureComponent2D();
			Comp->TextureTarget = RT_B;
			Comp->bCaptureEveryFrame = true;
			Comp->bCaptureOnMovement = true;
			Comp->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
		}
	}
}

void AMultiCamCoordinator::UpdateFromPC(APlayerController* PC, ASceneCapture2D* Cap)
{
	if (!PC)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("NO PC"));
		}
		return;
	}
	else if (!Cap)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("NO CAP"));
		}
		return;
	}

	APlayerCameraManager* PCM = PC->PlayerCameraManager;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("PCM: ") + (PCM ? PCM->GetName() : TEXT("null")));
	}
	if (!PCM) return;

	Cap->SetActorLocation(PCM->GetCameraLocation());
	Cap->SetActorRotation(PCM->GetCameraRotation());
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("PC: ") + PC->GetName() + TEXT(" at ") + PCM->GetCameraLocation().ToString());
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Capture at ") + Cap->GetActorLocation().ToString() + TEXT("Capture Name is ") + Cap->GetName());
	}
	if (USceneCaptureComponent2D* Comp = Cap->GetCaptureComponent2D())
	{
		Comp->FOVAngle = PCM->GetFOVAngle();
	}
}

void AMultiCamCoordinator::OnRep_TargetA()
{
	EnsureCapturesSpawned();
}

void AMultiCamCoordinator::OnRep_TargetB()
{
	EnsureCapturesSpawned();
}

void AMultiCamCoordinator::SetTargets(APlayerController* InA, APlayerController* InB)
{
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("[MultiCam] Server setting targets: A=%s B=%s"), *GetNameSafe(InA), *GetNameSafe(InB));
		UE_LOG(LogTemp, Log, TEXT("[MultiCam] My name is %s"), *GetNameSafe(this));
		TargetPC_A = InA;
		TargetPC_B = InB;
		// On clients, OnRep_* will spawn captures if needed
	}
}
