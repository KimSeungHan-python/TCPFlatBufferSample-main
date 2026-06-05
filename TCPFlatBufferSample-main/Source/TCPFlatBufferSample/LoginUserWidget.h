// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LoginUserWidget.generated.h"

class UEditableTextBox;
class UButton;
class UTCPClientSubsystem;
class URegisterWidget;

/**
 * 
 */
UCLASS()
class TCPFLATBUFFERSAMPLE_API ULoginUserWidget : public UUserWidget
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
	UButton* LoginButton;

	UPROPERTY(meta = (BindWidget))
	UButton* RegisterPageButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<URegisterWidget> RegisterWidgetClass;
	
private:
	UFUNCTION()
	void HandleLoginClicked();

	UFUNCTION()
	void HandleRegisterPageClicked();

public:
	UFUNCTION(BlueprintCallable)
	UTCPClientSubsystem* GetTCP() const;
	
};
