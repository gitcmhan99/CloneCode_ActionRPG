// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "IAttackUnit.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Tank.generated.h"

UCLASS()
class RPG_API ATank : public AActor, public IIAttackUnit
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATank();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


    // IIAttackUnit을(를) 통해 상속됨
    void Attack() override;

};
