#pragma once

#include "CoreMinimal.h"

struct FGamerDataReport;

/**
 * Reputation per player and place (docs/32 13.2): 0..max_points in tiers. Data in reputation.json.
 * The functions are pure so tests can check them exactly.
 */

struct FGamerPlaceDef
{
	FName Id;
	FString Name;
};

/** What earned the reputation. */
enum class EGamerReputationSource : uint8
{
	Delivery,
	Quest,
	Bounty
};

struct GAMER_API FGamerReputationData
{
	int32 MaxPoints = 1000;
	/** Points needed for tier 1, 2, ... (ascending, the first is 0). */
	TArray<int32> TierThresholds;
	TArray<FGamerPlaceDef> Places;
	int32 DeliveryGain = 0;
	int32 QuestGain = 0;
	int32 BountyGain = 0;
	bool bLoaded = false;

	const FGamerPlaceDef* FindPlace(FName Place) const;
	/** Tier (1 ..) for these points, 0 without data. */
	int32 TierFor(int32 Points) const;
	/** Points + Delta, kept inside 0..MaxPoints. */
	int32 Add(int32 Points, int32 Delta) const;
	int32 GainFor(EGamerReputationSource Source) const;
};

namespace GamerData
{
	inline const TCHAR* const ReputationFile = TEXT("reputation.json");

	/** Loads and checks reputation.json. Missing file: empty set and that is fine unless bRequired. Returns true without errors. */
	GAMER_API bool LoadReputation(const FString& Directory, FGamerReputationData& Out, FGamerDataReport& Report, bool bRequired = false);
}
