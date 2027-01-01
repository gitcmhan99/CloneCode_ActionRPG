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
    Super::PossessedBy(NewController);

    if (AbilitySystemComponent)
    {
        //void UAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
        //InOwnerActor  : HP를 소유
        //InAvatarActor : HP를 사용
        AbilitySystemComponent->InitAbilityActorInfo(this, this);

        AttributeSet->SetMaxHealth(100.0f);
        AttributeSet->SetHealth(100.0f);

        // 초기 체력 설정이 끝난 뒤부터 Health 변경 알림을 받는다.
        //GetGameplayAttributeValueChangeDelegate
        if (!HealthChangeHandle.IsValid())
        {
            //FGameplayAttribute Attribute
            FOnGameplayAttributeValueChange& FOGAVC = AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate
            (
                URPGAttributeSet::GetHealthAttribute()
            );

            HealthChangeHandle = FOGAVC.AddUObject(this, &ARPGCharacterBase::OnHealthValueChanged);
        }
    }
}

void ARPGCharacterBase::UnPossessed()
{
    Super::UnPossessed();
}

void ARPGCharacterBase::OnRep_Controller()
{
    Super::OnRep_Controller();

    if (AbilitySystemComponent)
    {
        //정보 갱신
        AbilitySystemComponent->RefreshAbilityActorInfo();
    }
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

void ARPGCharacterBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (IsValid(AbilitySystemComponent) &&
        HealthChangeHandle.IsValid())
    {
        AbilitySystemComponent
            ->GetGameplayAttributeValueChangeDelegate(
                URPGAttributeSet::GetHealthAttribute()
            )
            .Remove(HealthChangeHandle);
    }

    //이벤트 등록 정보를 초기화
    HealthChangeHandle.Reset();

    Super::EndPlay(EndPlayReason);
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

void ARPGCharacterBase::TestHealthValue()
{
    if (!IsValid(AttributeSet))
    {
        return;
    }

    const float baseMaxValue = AttributeSet->MaxHealth.GetBaseValue();
    const float baseValue = AttributeSet->Health.GetBaseValue();


    MYLOG("Start0");

    AttributeSet->SetMaxHealth(100.0f);
    AttributeSet->SetHealth(100.0f);

    MYLOG("Value Set Complete %f, %f", AttributeSet->Health.GetBaseValue(), AttributeSet->GetHealth());

    const float changeValue = AttributeSet->Health.GetBaseValue() - 30.0f;

    const FGameplayAttribute HP = URPGAttributeSet::GetHealthAttribute();

    AbilitySystemComponent->SetNumericAttributeBase(
        HP,
        changeValue
    );

    MYLOG("Complete %f, %f", AttributeSet->Health.GetBaseValue(), AttributeSet->GetHealth());
}

void ARPGCharacterBase::TestHealthValueEffect()
{
    if (!IsValid(AbilitySystemComponent))
    {
        MYLOG_ERROR("AbilitySystemComponent.NoyIsValid");
        return;
    }

    if (!IsValid(AttributeSet))
    {
        MYLOG_ERROR("AttributeSet.NoyIsValid");
        return;
    }

    if (!TestDamageEffect)
    {
        MYLOG_ERROR("TestDamageEffect.NoyIsValid");
        return;
    }

    const float oldHealth = GetHealth();

    //1. FGameplayEffectContextHandle
    FGameplayEffectContextHandle effectContext = AbilitySystemComponent->MakeEffectContext();

    //2. FGameplayEffectSpecHandle
    //MakeOutgoingSpec(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level, FGameplayEffectContextHandle Context)
    FGameplayEffectSpecHandle specHandle = AbilitySystemComponent->MakeOutgoingSpec(
        TestDamageEffect,
        1.0f,
        effectContext
    );

    if (!specHandle.IsValid())
    {
        MYLOG_ERROR("specHandle.NoyIsValid");
        return;
    }

    //3. ApplyGameplayEffectSpecToSelf
    //ApplyGameplayEffectSpecToSelf(const FGameplayEffectSpec &Spec, FPredictionKey PredictionKey)
    AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*specHandle.Data.Get());

    MYLOG("TestHealthValueEffect > oldHealth: %f, GetHealth: %f", oldHealth, GetHealth());
}

//UPROPERTY(BlueprintCallable, Category = "GAS|Test")
void ARPGCharacterBase::TestGamplayTags()
{
    //1. GameplayTag를 로드하기
    const FGameplayTag Tag_Damage = FGameplayTag::RequestGameplayTag(
        FName(TEXT("Damage")),
        false
    );

    const FGameplayTag Tag_DamageFire = FGameplayTag::RequestGameplayTag(
        FName(TEXT("Damage.Fire")),
        false
    );

    const FGameplayTag Tag_DamageIce = FGameplayTag::RequestGameplayTag(
        FName(TEXT("Damage.Ice")),
        false
    );

    const FGameplayTag Tag_DamageCritical = FGameplayTag::RequestGameplayTag(
        FName(TEXT("Damage.Critical")),
        false
    );

    //2. Tag 검증하기
    if (!Tag_Damage.IsValid() ||
        !Tag_DamageFire.IsValid() ||
        !Tag_DamageIce.IsValid() ||
        !Tag_DamageCritical.IsValid())
    {
        MYLOG_ERROR("Tag 검증 오류");

        return;
    }

    //3.  (Option)
    bool isDamageFireMatch = Tag_DamageFire.MatchesTag(Tag_Damage);
    bool isDamageFireMatchExact = Tag_DamageFire.MatchesTagExact(Tag_Damage);

    MYLOG("isDamageFireMatch: %s", isDamageFireMatch ? TEXT("TRUE") : TEXT("FALSE"));
    MYLOG("isDamageFireMatchExact: %s", isDamageFireMatchExact ? TEXT("TRUE") : TEXT("FALSE"));

    //4. FGameplayTagContainer 태그 등록
    FGameplayTagContainer eventTags;

    eventTags.AddTag(Tag_DamageFire);
    eventTags.AddTag(Tag_DamageCritical);

    //활용 함수
    eventTags.HasTag(Tag_DamageFire);
    eventTags.HasTagExact(Tag_DamageFire);

    eventTags.RemoveTag(Tag_DamageCritical);

    MYLOG("RemoveTag: %s", *eventTags.ToString());
}

void ARPGCharacterBase::OnHealthValueChanged(const FOnAttributeChangeData& Data)
{
    const float OldValue = Data.OldValue;
    const float NewValue = Data.NewValue;

    const float DeltaValue = NewValue - OldValue;

    MYSCREENLOG("OnHealthValueChanged %f, %f, %f",OldValue, NewValue, DeltaValue);
}
