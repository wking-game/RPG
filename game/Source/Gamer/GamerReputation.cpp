#include "GamerReputation.h"

#include "GamerDataLoader.h"
#include "GamerJsonTable.h"

// Validation messages are German on purpose: they are read by whoever edits reputation.json.

const FGamerPlaceDef* FGamerReputationData::FindPlace(FName Place) const
{
	return Places.FindByPredicate([Place](const FGamerPlaceDef& P) { return P.Id == Place; });
}

int32 FGamerReputationData::TierFor(int32 Points) const
{
	int32 Tier = 0;
	for (const int32 Threshold : TierThresholds)
	{
		if (Points >= Threshold)
		{
			++Tier;
		}
	}
	return Tier;
}

int32 FGamerReputationData::Add(int32 Points, int32 Delta) const
{
	const int64 Sum = static_cast<int64>(Points) + Delta;
	return static_cast<int32>(FMath::Clamp<int64>(Sum, 0, MaxPoints));
}

int32 FGamerReputationData::GainFor(EGamerReputationSource Source) const
{
	switch (Source)
	{
	case EGamerReputationSource::Delivery: return DeliveryGain;
	case EGamerReputationSource::Quest: return QuestGain;
	case EGamerReputationSource::Bounty: return BountyGain;
	}
	return 0;
}

bool GamerData::LoadReputation(const FString& Directory, FGamerReputationData& Out, FGamerDataReport& Report, bool bRequired)
{
	using GamerJson::FRow;

	Out = FGamerReputationData();
	const int32 ErrorsBefore = Report.Errors.Num();
	TSharedPtr<FJsonObject> Root;
	uint32 Crc = 0;
	if (!GamerJson::ReadObjectFile(Directory, ReputationFile, Root, Crc, Report, !bRequired))
	{
		return Report.Errors.Num() == ErrorsBefore;
	}

	FRow Top(Root, ReputationFile, Report);
	Top.CheckKnown({ TEXT("schema"), TEXT("max_points"), TEXT("tier_thresholds"), TEXT("gains"), TEXT("places") });

	Top.GetInt(TEXT("max_points"), Out.MaxPoints, true);
	if (Out.MaxPoints <= 0)
	{
		Top.Error(TEXT("max_points muss größer als 0 sein"));
	}

	if (const TArray<TSharedPtr<FJsonValue>>* Thresholds = Top.GetArray(TEXT("tier_thresholds"), true))
	{
		for (const TSharedPtr<FJsonValue>& Value : *Thresholds)
		{
			if (!Value.IsValid() || Value->Type != EJson::Number || FMath::FloorToDouble(Value->AsNumber()) != Value->AsNumber())
			{
				Top.Error(TEXT("tier_thresholds darf nur ganze Zahlen enthalten"));
				continue;
			}
			const int32 Threshold = static_cast<int32>(Value->AsNumber());
			const bool bOrdered = Out.TierThresholds.Num() == 0 ? Threshold == 0 : Threshold > Out.TierThresholds.Last();
			if (!bOrdered || Threshold > Out.MaxPoints)
			{
				Top.Error(TEXT("tier_thresholds muss bei 0 beginnen, ansteigen und höchstens max_points erreichen"));
			}
			Out.TierThresholds.Add(Threshold);
		}
		if (Out.TierThresholds.Num() == 0)
		{
			Top.Error(TEXT("tier_thresholds ist leer"));
		}
	}

	if (const TSharedPtr<FJsonObject> Gains = Top.GetSubObject(TEXT("gains"), true))
	{
		FRow Row(Gains, FString::Printf(TEXT("%s, gains"), ReputationFile), Report);
		Row.CheckKnown({ TEXT("delivery"), TEXT("quest"), TEXT("bounty") });
		Row.GetInt(TEXT("delivery"), Out.DeliveryGain, true);
		Row.GetInt(TEXT("quest"), Out.QuestGain, true);
		Row.GetInt(TEXT("bounty"), Out.BountyGain, true);
		if (Out.DeliveryGain < 0 || Out.QuestGain < 0 || Out.BountyGain < 0)
		{
			Row.Error(TEXT("Gewinne dürfen nicht negativ sein"));
		}
	}

	if (const TArray<TSharedPtr<FJsonValue>>* Places = Top.GetArray(TEXT("places"), true))
	{
		for (int32 Index = 0; Index < Places->Num(); ++Index)
		{
			const TSharedPtr<FJsonValue>& Value = (*Places)[Index];
			const FString Context = FString::Printf(TEXT("%s, Ort %d"), ReputationFile, Index + 1);
			if (!Value.IsValid() || Value->Type != EJson::Object)
			{
				Report.Errors.Add(FString::Printf(TEXT("%s: ist kein Objekt { ... }"), *Context));
				continue;
			}
			FRow Row(Value->AsObject(), Context, Report);
			Row.CheckKnown({ TEXT("id"), TEXT("name") });
			FString Id;
			FGamerPlaceDef Place;
			Row.GetString(TEXT("id"), Id, true);
			Row.GetString(TEXT("name"), Place.Name, true);
			if (!GamerJson::IsSnakeCase(Id))
			{
				Row.Error(TEXT("id muss snake_case sein"));
				continue;
			}
			Place.Id = FName(*Id);
			if (Out.FindPlace(Place.Id))
			{
				Row.Error(TEXT("id ist doppelt"));
				continue;
			}
			Out.Places.Add(MoveTemp(Place));
		}
	}

	Out.bLoaded = Report.Errors.Num() == ErrorsBefore;
	return Out.bLoaded;
}
