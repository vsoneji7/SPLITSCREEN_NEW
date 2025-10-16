// Fill out your copyright notice in the Description page of Project Settings.
#include "Split_GameMode.h"
#include "Engine/GameViewportClient.h"
#include "Blueprint/UserWidget.h"
#include "MultiCamCoordinator.h"
#include "Components/Image.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/GameViewportClient.h"


ASplit_GameMode::ASplit_GameMode()
{
	static ConstructorHelpers::FClassFinder<UUserWidget> WBPClass(TEXT("/Game/UI/W_RT_Split.W_RT_Split_C"));
	if (WBPClass.Succeeded())
	{
		SplitWidgetClass = WBPClass.Class;
	}
}

void ASplit_GameMode::BeginPlay()
{
	Super::BeginPlay();

	DisableWorldRendering();
	CreateAndShowWidget();
}

void ASplit_GameMode::CreateAndShowWidget()
{
	if (!SplitWidget && SplitWidgetClass)
	{
		SplitWidget= CreateWidget<UUserWidget>(GetWorld(), SplitWidgetClass);
		if (SplitWidget)
		{
			SplitWidget->AddToViewport(9999);
		}
	}
	else
	{
		// add to viewport if not already
		if (SplitWidget && !SplitWidget->IsInViewport())
		{
			SplitWidget->AddToViewport(9999);
		}
	}
}

void ASplit_GameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	PCs.AddUnique(NewPlayer);

	if (Coordinator && PCs.Num() >= 2)
	{
		Coordinator->SetTargets(PCs[0], PCs[1]);
		

		UE_LOG(LogTemp, Log, TEXT("[MultiCam] setting these two player controllers: A=%s B=%s"), *GetNameSafe(PCs[0]), *GetNameSafe(PCs[1]));

		if (!SplitWidget)
		{
			CreateAndShowWidget();
		}

		ApplyRenderTargetsToWidget();
		
	}
}

void ASplit_GameMode::ApplyRenderTargetsToWidget()
{
	if (!SplitWidget || !Coordinator) return;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Applying RTs to widget"));
	}

	static const FName ImgA_Name(TEXT("Image_A"));
	static const FName ImgB_Name(TEXT("Image_B"));

	if (UWidget* WA = SplitWidget-> GetWidgetFromName((ImgA_Name)))
	{
		if (UImage* Image_A = Cast<UImage>(WA))
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Setting Brush for A"));
			}
			FSlateBrush BrushA;
			BrushA.SetResourceObject(Coordinator->GetRTA());
			BrushA.ImageSize = FVector2D(960.f, 1080.f);
			Image_A->SetBrush(BrushA);
		}
	}

	if (UWidget* WB = SplitWidget->GetWidgetFromName(ImgB_Name))
	{
		if (UImage* Image_B = Cast<UImage>(WB))
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("setting Brush for B"));
			}
			FSlateBrush BrushB;
			BrushB.SetResourceObject(Coordinator->GetRTB());
			BrushB.ImageSize = FVector2D(960.f, 1080.f);
			Image_B->SetBrush(BrushB);
		}
	}
}


void ASplit_GameMode::DisableWorldRendering() const
{
	// if (UGameViewportClient* GVC = GetWorld() ? GetWorld()->GetGameViewport() : nullptr)
	// {
	// 	GVC->bDisableWorldRendering = true;  // same as the BP node "Set Disable World Rendering"
	// }
}





