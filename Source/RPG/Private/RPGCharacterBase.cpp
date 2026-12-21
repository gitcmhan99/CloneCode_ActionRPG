// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGCharacterBase.h"
#include "RPG.h"

// Sets default values
ARPGCharacterBase::ARPGCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


    { //IAbilitySystemInterface

        //컴포넌트 생성
        AbilitySystemComponent = CreateDefaultSubobject<URPGAbilitySystemComponent>(TEXT("RPGAbilitySystemComponent"));
        //네트워크 복제 활성화
        AbilitySystemComponent->SetIsReplicated(true);

        AttributeSet = CreateDefaultSubobject<URPGAttributeSet>(TEXT("URPGAttributeSet"));
    }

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

    AActor* testActor = this;

    IAbilitySystemInterface* AbilitySystemInterface =
        Cast<IAbilitySystemInterface>(testActor);

    if (AbilitySystemInterface == nullptr)
    {
        MYSCREENLOG_ERROR("[GAS] AbilitySystemInterface Null");
        return;
    }

    MYSCREENLOG("[GAS] AbilitySystemInterface Sucess");


    UAbilitySystemComponent* ASC = AbilitySystemInterface->GetAbilitySystemComponent();

    if (!IsValid(ASC))
    {
        MYSCREENLOG_ERROR("[GAS] ASC Null");
        return;
    }

    MYSCREENLOG("[GAS] ASC Sucess");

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




UAbilitySystemComponent* ARPGCharacterBase::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

float ARPGCharacterBase::GetHealth() const
{
    if (!AttributeSet)
    {
        return 1.0f;
    }

    return AttributeSet->GetHealth();
}

float ARPGCharacterBase::GetMaxHealth() const
{
    if (!AttributeSet)
    {
        return 1.0f;
    }

    return AttributeSet->GetMaxHealth();
}
