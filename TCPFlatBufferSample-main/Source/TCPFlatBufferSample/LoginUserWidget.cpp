// Fill out your copyright notice in the Description page of Project Settings.


#include "LoginUserWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "TCPClientSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "RegisterWidget.h"

void ULoginUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UTCPClientSubsystem* TCP = GetGameInstance()->GetSubsystem<UTCPClientSubsystem>();

	TCP->Connect(TEXT("127.0.0.1"), 35000);

	UE_LOG(LogTemp, Warning, TEXT("Connected Server"));

	if (LoginButton)
	{
		LoginButton->OnClicked.AddDynamic(this, &ULoginUserWidget::HandleLoginClicked);
	}

	if (RegisterPageButton)
	{
		RegisterPageButton->OnClicked.AddDynamic(this, &ULoginUserWidget::HandleRegisterPageClicked);
	}

	// 비밀번호 박스는 BP에서 Is Password 체크해도 됨.
	if (PasswordTextBox)
	{
		PasswordTextBox->SetIsPassword(true);
	}
}

void ULoginUserWidget::NativeDestruct()
{
	if (LoginButton)
	{
		LoginButton->OnClicked.RemoveDynamic(this, &ULoginUserWidget::HandleLoginClicked);
	}

	if (RegisterPageButton)
	{
		RegisterPageButton->OnClicked.RemoveDynamic(this, &ULoginUserWidget::HandleRegisterPageClicked);
	}

	Super::NativeDestruct();
}

void ULoginUserWidget::HandleLoginClicked()
{
	if (!IDTextBox || !PasswordTextBox)
	{
		return;
	}

	const FString ID = IDTextBox->GetText().ToString();
	const FString Password = PasswordTextBox->GetText().ToString();

	if (ID.IsEmpty() || Password.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("ID or Password is empty"));
		return;
	}

	UTCPClientSubsystem* TCP = GetTCP();
	if (!TCP)
	{
		UE_LOG(LogTemp, Error, TEXT("TCP Subsystem is null"));
		return;
	}

	TCP->SendLogin(ID, Password);
}

void ULoginUserWidget::HandleRegisterPageClicked()
{
	if (!RegisterWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("RegisterWidgetClass is not set"));
		return;
	}

	APlayerController* PC = GetOwningPlayer();

	if (!PC)
	{
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	}

	if (!PC)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerController is null"));
		return;
	}

	URegisterWidget* RegisterWidget = CreateWidget<URegisterWidget>(PC, RegisterWidgetClass);

	if (!RegisterWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create RegisterWidget"));
		return;
	}

	RegisterWidget->AddToViewport();

	RemoveFromParent();

	UE_LOG(LogTemp, Warning, TEXT("Open Register UI"));
}

UTCPClientSubsystem* ULoginUserWidget::GetTCP() const
{
	if (UGameInstance* GI = GetGameInstance())
	{
		return GI->GetSubsystem<UTCPClientSubsystem>();
	}

	return nullptr;
}
