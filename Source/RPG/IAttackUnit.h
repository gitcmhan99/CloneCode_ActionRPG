// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "RPG.h"
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IAttackUnit.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UIAttackUnit : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class RPG_API IIAttackUnit
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
    virtual void Attack() = 0;
    virtual void Print() //언리얼만 인터페이스 안에 정의 가능!!!
    {
        MYLOG("void Print()");
    }
};
