// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "RPG.h"

URPGAttributeSet::URPGAttributeSet()
    : Health(1.0f)
    , MaxHealth(1.0f)
{
}

void URPGAttributeSet::PostGameplayEffectExecute(const  FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    const FGameplayAttribute& GameplayAttribute = Data.EvaluatedData.Attribute;

    const float Magnitude = Data.EvaluatedData.Magnitude;

    MYLOG("PostGameplayEffectExecute GameplayAttribute: %s, Magnitude: %.1f", *GameplayAttribute.GetName(), Magnitude);
}
