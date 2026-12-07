// Copyright 2026 Ashkan Abedi.

#include "ValidatorNotifications.h"

#include "AssetImportValidatorLog.h"
#include "Framework/Application/SlateApplication.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Logging/MessageLog.h"
#include "Widgets/Notifications/SNotificationList.h"

#define LOCTEXT_NAMESPACE "AssetImportValidator"

namespace AssetImportValidator
{
	void ShowFailureNotification(const FText& Message)
	{
		if (IsRunningCommandlet() || !FSlateApplication::IsInitialized())
		{
			return;
		}

		FNotificationInfo Info(Message);
		Info.bFireAndForget = true;
		Info.ExpireDuration = 6.0f;
		Info.Hyperlink = FSimpleDelegate::CreateLambda([]()
		{
			FMessageLog(MessageLogName).Open(EMessageSeverity::Info, /*bOpenEvenIfEmpty*/ true);
		});
		Info.HyperlinkText = LOCTEXT("ShowMessageLog", "Show Message Log");

		if (TSharedPtr<SNotificationItem> Item = FSlateNotificationManager::Get().AddNotification(Info))
		{
			Item->SetCompletionState(SNotificationItem::CS_Fail);
		}
	}
}

#undef LOCTEXT_NAMESPACE
