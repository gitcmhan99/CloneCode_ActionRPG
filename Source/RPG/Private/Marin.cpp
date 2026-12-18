// Fill out your copyright notice in the Description page of Project Settings.


#include "Marin.h"
#include "Tank.h"
#include "RPG.h"

// Sets default values
AMarin::AMarin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMarin::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMarin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMarin::Attack()
{
    MYSCREENLOG("AMarin::Attack()");
}

