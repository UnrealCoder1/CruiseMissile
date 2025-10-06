// Fill out your copyright notice in the Description page of Project Settings.


#include "FPS_Base_Cpp/Vehicles/CruiseMissile.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "Curves/CurveFloat.h"
#include "Components/TimelineComponent.h"
#include "FPS_Base_Cpp/ProjectFunctionLibrary/ShooterBaseFunctions.h"

// Sets default values
ACruiseMissile::ACruiseMissile()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->bRotationFollowsVelocity = false;
	ProjectileMovementComponent->bShouldBounce = true;
	ProjectileMovementComponent->ProjectileGravityScale = GravityScale;
}

// Called when the game starts or when spawned
void ACruiseMissile::BeginPlay()
{
	Super::BeginPlay();
	
	ProjectileMovementComponent->OnProjectileBounce.AddDynamic(this, &ACruiseMissile::OnProjectileBounce);

}

// Called every frame
void ACruiseMissile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ProjectileMovementComponent->Velocity = MissileBody->GetForwardVector() * ProjectileMovementComponent->MaxSpeed;

	SpeedShiftTimeline.TickTimeline(DeltaTime);

	MissileBody->SetRelativeRotation(FRotator{

		MissileBody->GetRelativeRotation().Pitch,

		MissileBody->GetRelativeRotation().Yaw,

		FMath::FInterpTo(
			MissileBody->GetRelativeRotation().Roll,
			TargetInterpRot, 
			DeltaTime,
			InterpSpeed
		)
	});

}

// Called to bind functionality to input
void ACruiseMissile::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if(APlayerController* PC = GetController<APlayerController>())
	{
		if(UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(IMC_CruiseMissile, 0);
		}
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(IA_MoveMissile, ETriggerEvent::Triggered, this, &ACruiseMissile::MoveMissile);
	}

	PlayerInputComponent->BindKey(EKeys::E, EInputEvent::IE_Pressed, this, &ACruiseMissile::ExplodeCruiseMissile);

	PlayerInputComponent->BindKey(EKeys::W, EInputEvent::IE_Pressed, this, &ACruiseMissile::StartSecondStageBooster);

}

void ACruiseMissile::ExplodeCruiseMissile()
{
	if (bCanExplode == false) { return; }
	bCanExplode = false;

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	APlayerCameraManager* PlayerCamManager = PC->PlayerCameraManager;

	PlayerCamManager->StartCameraFade(0.0f, 1.0f, 1.0f, FLinearColor::Black, true, true);

	UShooterBaseFunctions::GenerateGeneralExplosion(
		GetWorld(),
		BaseDamage,
		this,
		DamageRadius,
		ExplosionSound,
		ExplosionEffect,
		true,
		GetActorLocation()
	);
}

void ACruiseMissile::OnProjectileBounce(const FHitResult& ImpactResult, const FVector& ImpactVelocity)
{
	ExplodeCruiseMissile();
}

void ACruiseMissile::MoveMissile(const FInputActionInstance& ActionInstance)
{

	FVector2D MovementVector = ActionInstance.GetValue().Get<FVector2D>();

	FRotator BaseRot = GetActorRotation();

	if (FMath::Abs(MovementVector.X) > KINDA_SMALL_NUMBER)
	{
		TargetInterpRot = FMath::Clamp(MovementVector.X, -1.0f, 1.0f) * MaxRollInterpRot;
	}
	else
	{
		TargetInterpRot = 0.0f;
	}

	SetActorRotation(
		FRotator{ 
		FMath::Clamp(BaseRot.Pitch + -1 * MovementVector.Y * ControlsSensitivity, -70.0f, 70.0f),
		BaseRot.Yaw + MovementVector.X * ControlsSensitivity,
		BaseRot.Roll }
		);

}

void ACruiseMissile::StartSecondStageBooster()
{
	if (bBoosterStarted != false) return;
	bBoosterStarted = true;

	FOnTimelineFloat Progress;
	Progress.BindUFunction(this, FName("TimelineAction"));
	SpeedShiftTimeline.AddInterpFloat(BoosterSpeedShift, Progress);

	SpeedShiftTimeline.SetLooping(false);
	SpeedShiftTimeline.PlayFromStart();
}

void ACruiseMissile::TimelineAction(float Alpha)
{
	ProjectileMovementComponent->MaxSpeed = FMath::Lerp(ProjectileMovementComponent->MaxSpeed, BoosterSpeed, Alpha);
}

