#include "Character/BaseCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "DataAsset/EnhancedInputData.h"
#include "DataAsset/BaseCharacterData.h"

#include "Component/AttackComponent.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	// spring arm
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->bUsePawnControlRotation = true;
	SpringArmComponent->TargetArmLength = 400.f;
	SpringArmComponent->AddLocalOffset(FVector(0.f, 0.f, 40.f));

	// follow camera
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent);
	CameraComponent->bUsePawnControlRotation = false;

	//
	bUseControllerRotationYaw = false;

	// Character Movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);

	// Attack Component
	AttackComponent = CreateDefaultSubobject<UAttackComponent>(TEXT("Attack Component"));
}

void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	AddMappingContextForCharacter();

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (EnhancedInputComponent && EnhancedInputData)
	{
		// New logic for binding input actions using Enhanced Input System
		EnhancedInputComponent->BindAction(EnhancedInputData->IA_Look, ETriggerEvent::Triggered, this, &ABaseCharacter::Look);
		EnhancedInputComponent->BindAction(EnhancedInputData->IA_Move, ETriggerEvent::Triggered, this, &ABaseCharacter::Move);
		EnhancedInputComponent->BindAction(EnhancedInputData->IA_Attack, ETriggerEvent::Started, this, &ABaseCharacter::AttackPressed);
	}
}

void ABaseCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (AttackComponent && BaseCharacterData)
		AttackComponent->SetupAttackComponent(BaseCharacterData);
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseCharacter::I_PlayAttackMontage(UAnimMontage* AttackMontage)
{
	PlayAnimMontage(AttackMontage);
}

void ABaseCharacter::I_AN_EndAttack()
{
	if (AttackComponent)
	{
		AttackComponent->EN_EndAttack();
	}
}

FVector ABaseCharacter::I_GetSocketLocation(const FName& SocketName) const
{
	if (!GetMesh())
		return FVector();
	return GetMesh()->GetSocketLocation(SocketName);
}

void ABaseCharacter::I_ANS_BeginTraceHit()
{
	if (AttackComponent)
		AttackComponent->SetupTraceHit();
}

void ABaseCharacter::I_ANS_TraceHit()
{
	if (AttackComponent)
		AttackComponent->TraceHit();
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseCharacter::AddMappingContextForCharacter()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());

	if (PlayerController->GetLocalPlayer() == nullptr)
		return;

	UEnhancedInputLocalPlayerSubsystem* EnhanceInputSubSystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());

	if (EnhanceInputSubSystem && EnhancedInputData)
		EnhanceInputSubSystem->AddMappingContext(EnhancedInputData->DefaultMappingContext, 0);
}

void ABaseCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (LookAxisVector.X != 0.f)
		AddControllerYawInput(LookAxisVector.X);

	if (LookAxisVector.Y != 0.f)
		AddControllerPitchInput(LookAxisVector.Y);
}

void ABaseCharacter::Move(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	//											y    z    x
	//										(pitch, yaw, roll)
	const FRotator MyControllerRotation = FRotator(0.f, GetControlRotation().Yaw, 0.f);

	// Forward movement
	const FVector ForwardDirection = MyControllerRotation.RotateVector(FVector::ForwardVector);

	if (LookAxisVector.Y != 0.f)
		AddMovementInput(ForwardDirection, LookAxisVector.Y);

	// Right movement
	const FVector RightDirection = MyControllerRotation.RotateVector(FVector::RightVector);
	if (LookAxisVector.X != 0.f)
		AddMovementInput(RightDirection, LookAxisVector.X);
}

void ABaseCharacter::AttackPressed()
{
	if (AttackComponent)
		AttackComponent->RequestAttack();
}
