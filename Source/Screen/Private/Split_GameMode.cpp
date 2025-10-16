// Fill out your copyright notice in the Description page of Project Settings.

#include "Engine/GameViewportClient.h"
#include "Blueprint/UserWidget.h"
#include "MultiCamCoordinator.h"
#include "Split_GameMode.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
#include "Blueprint/WidgetTree.h"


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
}

void ASplit_GameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	PCs.AddUnique(NewPlayer);

	if (!Coordinator && PCs.Num() > 2)
	{
		Coordinator = GetWorld()->SpawnActor<AMultiCamCoordinator>();

		if (Coordinator)
		{
			Coordinator->SetTargets(PCs[0], PCs[1]);
		}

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

	static const FName ImgA_Name(TEXT("Image_A"));
	static const FName ImgB_Name(TEXT("Image_B"));

	if (UWidget* WA = SplitWidget-> GetWidgetFromName((ImgA_Name)))
	{
		if (UImage* Image_A = Cast<UImage>(WA))
		{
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
			FSlateBrush BrushB;
			BrushB.SetResourceObject(Coordinator->GetRTB());
			BrushB.ImageSize = FVector2D(960.f, 1080.f);
			Image_B->SetBrush(BrushB);
		}
	}
}





