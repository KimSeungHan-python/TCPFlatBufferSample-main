// Fill out your copyright notice in the Description page of Project Settings.


#include "RegisterWidget.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "TCPClientSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "LoginUserWidget.h"

void URegisterWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (RegisterButton)
	{
		RegisterButton->OnClicked.AddDynamic(this, &URegisterWidget::HandleRegisterClicked);
	}

	if (BackButton)
	{
		BackButton->OnClicked.AddDynamic(this, &URegisterWidget::HandleBackClicked);
	}

	//이건 뭐지?
	if (PasswordTextBox)
	{
		PasswordTextBox->SetIsPassword(true);
	}

}

void URegisterWidget::NativeDestruct()
{
	if (RegisterButton)
	{
		RegisterButton->OnClicked.RemoveDynamic(this, &URegisterWidget::HandleRegisterClicked);
	}

	if (BackButton)
	{
		BackButton->OnClicked.RemoveDynamic(this, &URegisterWidget::HandleBackClicked);
	}

	Super::NativeDestruct();
}

void URegisterWidget::HandleRegisterClicked()
{
	if (!IDTextBox || !PasswordTextBox || !NameTextBox)
	{
		return;
	}

	const FString ID = IDTextBox->GetText().ToString();
	const FString Password = PasswordTextBox->GetText().ToString();
	const FString Username = NameTextBox->GetText().ToString();

	if (ID.IsEmpty() || Password.IsEmpty() || Username.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Register input is empty"));
		return;
	}


	UTCPClientSubsystem* TCP = GetTCP();
	if (!TCP)
	{
		UE_LOG(LogTemp, Error, TEXT("TCP Subsystem is null"));
		return;
	}

	TCP->SendSignup(ID, Password, Username);

	OpenLoginWidget();
}

void URegisterWidget::HandleBackClicked()
{
	//로그인 UI로 돌아가기
	UE_LOG(LogTemp, Warning, TEXT("Back to Login UI"));

	OpenLoginWidget();
}

void URegisterWidget::OpenLoginWidget()
{
	if (!LoginWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("LoginWidgetClass is not set"));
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

	ULoginUserWidget* LoginWidget = CreateWidget<ULoginUserWidget>(PC, LoginWidgetClass);

	if (!LoginWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create LoginWidget"));
		return;
	}

	LoginWidget->AddToViewport();

	RemoveFromParent();
}

UTCPClientSubsystem* URegisterWidget::GetTCP() const
{
	if (UGameInstance* GI = GetGameInstance())
	{
		return GI->GetSubsystem<UTCPClientSubsystem>();
	}

	return nullptr;
}