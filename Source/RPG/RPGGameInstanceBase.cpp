// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGGameInstanceBase.h"
#include "RPG.h"
#include "Marin.h"

URPGGameInstanceBase::URPGGameInstanceBase()
{
    //UE_LOG(LogTemp, Warning, TEXT("URPGGameInstanceBase::URPGGameInstanceBase()"));

    MYLOG("URPGGameInstanceBase::URPGGameInstanceBase()");
    MYLOG("URPGGameInstanceBase::URPGGameInstanceBase() %d", 10);

    MYSCREENLOG("URPGGameInstanceBase::URPGGameInstanceBase() %d", 10);
}

void URPGGameInstanceBase::Init()
{
    Super::Init();

    //UE_LOG(LogTemp, Warning, TEXT("URPGGameInstanceBase::Init()"));
    MYLOG("URPGGameInstanceBase::Init()");

    MYSCREENLOG("URPGGameInstanceBase::Init()");

}

void URPGGameInstanceBase::Shutdown()
{
    Super::Shutdown();

    //UE_LOG(LogTemp, Warning, TEXT("URPGGameInstanceBase::Shutdown()"));
    MYLOG("URPGGameInstanceBase::Shutdown()");
}
