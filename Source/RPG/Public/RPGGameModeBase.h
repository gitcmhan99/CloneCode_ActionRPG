// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RPGGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class RPG_API ARPGGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
    /** 생성자 */
    ARPGGameModeBase();

    /**
     * 레벨을 초기 상태로 재설정
     * 일반적인 게임 플레이에서는 호출되지 않으며 자동화 테스트 등
     * 개발 과정의 편의성을 위해 재정의한 함수
     * 기본 ResetLevel 함수가 ActionRPG의 게임 구조에 적합하지 않아
     * 프로젝트에 맞게 동작하도록 재정의함
     */
    virtual void ResetLevel() override;

    /** GameOver() 호출 여부를 반환 */
    virtual bool HasMatchEnded() const override;

    /** 플레이어 사망, 제한 시간 초과, 게임 종료 시 호출 */
    UFUNCTION(BlueprintCallable, Category = Game)
    virtual void GameOver();

protected:
    /** 블루프린트에서 구현하는 게임 재시작 이벤트 */
    UFUNCTION(BlueprintImplementableEvent, Category = Game, meta = (DisplayName = "DoRestart", ScriptName = "DoRestart"))
    void K2_DoRestart();

    /** 블루프린트에서 구현하는 게임 종료 이벤트 */
    UFUNCTION(BlueprintImplementableEvent, Category = Game, meta = (DisplayName = "OnGameOver", ScriptName = "OnGameOver"))
    void K2_OnGameOver();

    /** 게임 종료 여부 (1비트 비트 필드) */
    UPROPERTY(BlueprintReadOnly, Category = Game)
    uint32 bGameOver : 1;
};
