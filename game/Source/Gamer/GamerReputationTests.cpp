#include "GamerReputation.h"
#include "GamerDataLoader.h"
#include "GamerReputationComponent.h"

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

// Run with: tools/test_data.ps1 -Filter Gamer.Reputation

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGamerReputationShippedTest, "Gamer.Reputation.ShippedDataIsValid",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FGamerReputationShippedTest::RunTest(const FString& Parameters)
{
	FGamerReputationData Data;
	FGamerDataReport Report;
	GamerData::LoadReputation(GamerData::DefaultDirectory(), Data, Report, true);
	for (const FString& Error : Report.Errors) { AddError(Error); }
	TestTrue(TEXT("loaded"), Data.bLoaded);
	TestEqual(TEXT("max points (docs/32 13.2)"), Data.MaxPoints, 1000);
	TestEqual(TEXT("three tiers (docs/32 13.2)"), Data.TierThresholds.Num(), 3);
	TestEqual(TEXT("eight trade places (docs/32 13.1)"), Data.Places.Num(), 8);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGamerReputationMathTest, "Gamer.Reputation.TiersAndLimits",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FGamerReputationMathTest::RunTest(const FString& Parameters)
{
	FGamerReputationData Data;
	Data.TierThresholds = { 0, 200, 600 };
	TestEqual(TEXT("start"), Data.TierFor(0), 1);
	TestEqual(TEXT("just below tier 2"), Data.TierFor(199), 1);
	TestEqual(TEXT("tier 2"), Data.TierFor(200), 2);
	TestEqual(TEXT("tier 3"), Data.TierFor(1000), 3);
	TestEqual(TEXT("never below 0"), Data.Add(10, -50), 0);
	TestEqual(TEXT("never above the maximum"), Data.Add(990, 50), 1000);
	TestEqual(TEXT("no overflow"), Data.Add(1000, MAX_int32), 1000);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGamerReputationSaveTest, "Gamer.Reputation.SaveRoundTrip",
	EAutomationTestFlags_ApplicationContextMask | EAutomationTestFlags::EngineFilter)

bool FGamerReputationSaveTest::RunTest(const FString& Parameters)
{
	const FName Place(TEXT("place_birkenfurt"));
	FGamerSaveRecord Saved;
	Saved.SetName(TEXT("place"), Place);
	Saved.SetInt(TEXT("points"), 250);
	FGamerSaveRecord In;
	In.SetRecords(TEXT("places"), { Saved });

	UGamerReputationComponent* First = NewObject<UGamerReputationComponent>();
	First->ReadSaveState(In);
	FGamerSaveRecord Out;
	First->WriteSaveState(Out);
	UGamerReputationComponent* Second = NewObject<UGamerReputationComponent>();
	Second->ReadSaveState(Out);

	TestEqual(TEXT("save key"), Second->GetSaveKey(), FString(TEXT("reputation")));
	TestEqual(TEXT("points survive"), Second->GetPoints(Place), 250);
	TestEqual(TEXT("tier survives"), Second->GetTier(Place), 2);
	return true;
}

#endif
