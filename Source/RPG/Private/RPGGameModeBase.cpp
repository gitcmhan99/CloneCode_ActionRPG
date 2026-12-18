// Fill out your copyright notice in the Description page of Project Settings.


#include "RPGGameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "RPGGameStateBase.h"
#include "RPGPlayerController.h"

ARPGGameModeBase::ARPGGameModeBase()
{
    GameStateClass = ARPGGameStateBase::StaticClass();
    PlayerControllerClass = ARPGPlayerController::StaticClass();

    bGameOver = false;
}

void ARPGGameModeBase::ResetLevel()
{
    K2_DoRestart(); //블루프린트에서 구현된 이벤트 호출
}

bool ARPGGameModeBase::HasMatchEnded() const
{
    return bGameOver;
}

void ARPGGameModeBase::GameOver()
{
    if (bGameOver)
    {
        return;
    }

    K2_OnGameOver(); //블루프린트에서 구현된 이벤트 호출
    bGameOver = true;
}
