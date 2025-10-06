// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "InputAction.h"
#include "NiagaraSystem.h"
#include "Components/TimelineComponent.h"
#include "Curves/CurveFloat.h"
#include "InputMappingContext.h"
#include "CruiseMissile.generated.h"

UCLASS()
class FPS_BASE_CPP_API ACruiseMissile : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACruiseMissile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	UProjectileMovementComponent* ProjectileMovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USceneComponent* MissileBody;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	float GravityScale;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	float BaseDamage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	float DamageRadius;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	float BoosterSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	UNiagaraSystem* ExplosionEffect;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generals")
	UCurveFloat* BoosterSpeedShift;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generals")
	USoundBase* ExplosionSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generals")
	float MaxRollInterpRot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generals")
	float InterpSpeed = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generals")
	float ControlsSensitivity = 0.7f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* IA_MoveMissile;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* IMC_CruiseMissile;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void ExplodeCruiseMissile();

	UFUNCTION()
	void OnProjectileBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity);

	void MoveMissile(const FInputActionInstance& ActionInstance);

	void StartSecondStageBooster();

	bool GetBoosterStatus() { return bBoosterStarted; }

	float GetTargetInterpRot() { return TargetInterpRot; }

	UFUNCTION()
	void TimelineAction(float Alpha);

private:

	bool bCanExplode = true;

	bool bBoosterStarted = false;

	FTimeline SpeedShiftTimeline;

	float TargetInterpRot = 0.0f;

};
