// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Split_GameMode.generated.h"

/**
 * 
 */
UCLASS()
class ASplit_GameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ASplit_GameMode();

	virtual void BeginPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	void SetCoordinator(class AMultiCamCoordinator* InCoord) { Coordinator = InCoord; }

protected:

	UPROPERTY(EditDefaultsOnly, Category="RTSplit|UI")
	TSubclassOf<class UUserWidget> SplitWidgetClass;

private:

	UPROPERTY(EditAnywhere, Category="RTSplit|UI")
	TArray<APlayerController*> PCs;

	UPROPERTY(EditAnywhere, Category="RTSplit|UI")
	class AMultiCamCoordinator* Coordinator = nullptr;

	UPROPERTY(EditAnywhere, Category="RTSplit|UI")
	class UUserWidget* SplitWidget = nullptr;

	void DisableWorldRendering() const;
	void CreateAndShowWidget();
	void ApplyRenderTargetsToWidget(); // bind Coordinator->RT_A/RT_B into ImgA/ImgB
	
};

