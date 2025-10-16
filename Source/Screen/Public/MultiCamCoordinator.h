// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MultiCamCoordinator.generated.h"

UCLASS()
class SCREEN_API AMultiCamCoordinator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMultiCamCoordinator();

	UPROPERTY(ReplicatedUsing=OnRep_TargetA, EditAnywhere, Category = "RTSplit")
	APlayerController* TargetPC_A = nullptr;

	UPROPERTY(ReplicatedUsing=OnRep_TargetB, EditAnywhere, Category="RTSplit")
	APlayerController* TargetPC_B = nullptr;

	UPROPERTY(EditAnywhere, Category="RTSplit")
	class UTextureRenderTarget2D* RT_A = nullptr;

	UPROPERTY(EditAnywhere, Category="RTSplit")
	class UTextureRenderTarget2D* RT_B = nullptr;

	// Accessors for GameMode to bind in UI
	UTextureRenderTarget2D* GetRTA() const { return RT_A; }
	UTextureRenderTarget2D* GetRTB() const { return RT_B; }

	// ASceneCapture2D actors we spawn locally
	UPROPERTY(EditAnywhere, Category="RTSplit")
	class ASceneCapture2D* CaptureA = nullptr;

	UPROPERTY(EditAnywhere, Category="RTSplit")
	class ASceneCapture2D* CaptureB = nullptr;

	void SetTargetPCAandB();
	// AActor
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// Called when the server updates which PCs to follow
	UFUNCTION() void OnRep_TargetA();
	UFUNCTION() void OnRep_TargetB();

	void SetTargets(APlayerController* InA, APlayerController* InB);
	

protected:
	// Called when the game starts or when spawned
	void CreateRenderTargets();          // builds two 960x1080 RTs
	void EnsureCapturesSpawned();        // spawns SceneCapture2D and binds RTs
	void UpdateFromPC(APlayerController* PC, class ASceneCapture2D* Cap);

};
