// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RegisterWidget.generated.h"


class UEditableTextBox;
class UButton;
class UTCPClientSubsystem;
class ULoginUserWidget;

/**
 * 
 */
UCLASS()
class TCPFLATBUFFERSAMPLE_API URegisterWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* IDTextBox;

	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* PasswordTextBox;

	UPROPERTY(meta = (BindWidget))
	UEditableTextBox* NameTextBox;

	UPROPERTY(meta = (BindWidget))
	UButton* RegisterButton;

	UPROPERTY(meta = (BindWidget))
	UButton* BackButton;

	// 로그인 화면으로 돌아갈 때 생성할 위젯
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<ULoginUserWidget> LoginWidgetClass;

private:
	UFUNCTION()
	void HandleRegisterClicked();

	UFUNCTION()
	void HandleBackClicked();

	void OpenLoginWidget();
public:
	UTCPClientSubsystem* GetTCP() const;
};
