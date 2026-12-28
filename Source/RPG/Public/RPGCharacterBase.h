// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"

#include "RPGAbilitySystemComponent.h"
#include "RPGAttributeSet.h"

#include "AbilitySystemInterface.h"
#include "RPGCharacterBase.generated.h"


UCLASS()
class RPG_API ARPGCharacterBase : public ACharacter, public IAbilitySystemInterface //GAS 시스템 추가 상속
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ARPGCharacterBase();

public:
    virtual void PossessedBy(AController* NewController) override;
    virtual void UnPossessed() override;
    virtual void OnRep_Controller() override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

#pragma region BlueprintImplementableEvent

    UFUNCTION(BlueprintImplementableEvent)
    void OnHealthChanged(float DeltaValue, const struct FGameplayTagContainer& EventTags);

#pragma endregion


#pragma region IAbilitySystemInterface

    UPROPERTY()
    URPGAbilitySystemComponent* AbilitySystemComponent;

    // IAbilitySystemInterface을(를) 통해 상속됨
    UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    UPROPERTY(EditAnywhere)
    URPGAttributeSet* AttributeSet;

public:
    UFUNCTION(BlueprintCallable, Category = "Health")
    virtual float GetHealth() const;

    UFUNCTION(BlueprintCallable, Category = "Health")
    virtual float GetMaxHealth() const;


public:
    UFUNCTION(BlueprintCallable, Category = "Health")
    void TestHealthValue();


public:
    UPROPERTY(EditDefaultsOnly, Category = "GAS|Test")
    TSubclassOf<UGameplayEffect> TestDamageEffect;


    UFUNCTION(BlueprintCallable, Category = "Health")
    void TestHealthValueEffect();
    

#pragma endregion
};
