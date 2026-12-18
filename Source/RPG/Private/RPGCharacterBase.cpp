// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGCharacterBase.h"
#include "RPG.h"

// Sets default values
ARPGCharacterBase::ARPGCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    //컴포넌트 생성
    AbilitySystemComponent = CreateDefaultSubobject<URPGAbilitySystemComponent>(TEXT("RPGAbilitySystemComponent"));
    //네트워크 복제 활성화
    AbilitySystemComponent->SetIsReplicated(true);
}

void ARPGCharacterBase::PossessedBy(AController* NewController)
{
}

void ARPGCharacterBase::UnPossessed()
{
}

// Called when the game starts or when spawned
void ARPGCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARPGCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ARPGCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float ARPGCharacterBase::GetMaxHealth() const
{
    MYLOGTRACE("ARPGCharacterBase::GetMaxHealth()");

    //GAS 시스템에 있는 데이터를 사용

    return 100.0f;
}

float ARPGCharacterBase::GetHealth() const
{
    MYLOGTRACE("ARPGCharacterBase::GetHealth()");

    //GAS 시스템에 있는 데이터를 사용

    return 50.0f;
}

UAbilitySystemComponent* ARPGCharacterBase::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

