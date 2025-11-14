// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "STBGameCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ASTBGameCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(ReplicatedUsing=OnRep_Health, BlueprintReadWrite, meta=(AllowPrivateAccess))
	float Health = 100.0f;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class USoundBase> HurtSound;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

public:
	ASTBGameCharacter();

	/**
	 * Launches this character on the server.
	 *
	 * @details This is going to be split into three functions:
	 * - ServerLaunchCharacter					(you don't define this one; filled by Unreal Engine)
	 * - ServerLaunchCharacter_Validate			(MUST return true or else client will be disconnected; for anti-desync/"anti-cheat")
	 * - ServerLaunchCharacter_Implementation	(this is the actual logic that will be run on the server)
	 */
	UFUNCTION(Server, BlueprintCallable, WithValidation, Reliable)
	void ServerLaunchCharacter();

	/**
	 * Print a message on the owning client for this character.
	 * @details This is going to be split into two functions:
	 * - ClientPrintMessage					(you don't define this one; filled by Unreal Engine)
	 * - ClientPrintMessage_Implementation	(this is the actual logic that will be run on the owning client)
	 */
	UFUNCTION(Client, BlueprintCallable, Unreliable)
	void ClientPrintMessage(const FString& Message);

	/**
 	 * Play a sound at the location of this character.
 	 * @details This is going to be split into two functions:
 	 * - MulticastPlaySoundHere					(you don't define this one; filled by Unreal Engine)
 	 * - MulticastPlaySoundHere_Implementation	(this is the actual logic that will be run on the owning client)
 	 */
	UFUNCTION(NetMulticast, BlueprintCallable, Unreliable)
	void MulticastPlaySoundHere(class USoundBase* SoundToPlay);
protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

private:
	/** STBGameCharacter members */
	UFUNCTION()
	void OnRep_Health();

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay();

public:
	/** AActor interface */
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

