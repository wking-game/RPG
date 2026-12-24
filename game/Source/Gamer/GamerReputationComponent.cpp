#include "GamerReputationComponent.h"

#include "Engine/World.h"
#include "Gamer.h"
#include "GamerDataLoader.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "HAL/IConsoleManager.h"
#include "Net/UnrealNetwork.h"

UGamerReputationComponent::UGamerReputationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UGamerReputationComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(UGamerReputationComponent, Entries, COND_OwnerOnly);
}

const FGamerReputationData& UGamerReputationComponent::GetData()
{
	static FGamerReputationData Data;
	static bool bTried = false;
	if (!bTried)
	{
		bTried = true;
		FGamerDataReport Report;
		GamerData::LoadReputation(GamerData::DefaultDirectory(), Data, Report, true);
		for (const FString& Error : Report.Errors)
		{
			UE_LOG(LogGamer, Error, TEXT("%s"), *Error);
		}
	}
	return Data;
}

int32 UGamerReputationComponent::GetPoints(FName Place) const
{
	const FGamerReputationEntry* Entry = Entries.FindByPredicate([Place](const FGamerReputationEntry& E) { return E.Place == Place; });
	return Entry ? Entry->Points : 0;
}

int32 UGamerReputationComponent::GetTier(FName Place) const
{
	return GetData().TierFor(GetPoints(Place));
}

int32 UGamerReputationComponent::AddReputation(FName Place, int32 Delta)
{
	const FGamerReputationData& Data = GetData();
	if (!GetOwner() || !GetOwner()->HasAuthority() || !Data.bLoaded || !Data.FindPlace(Place))
	{
		return GetPoints(Place);
	}
	FGamerReputationEntry* Entry = Entries.FindByPredicate([Place](const FGamerReputationEntry& E) { return E.Place == Place; });
	if (!Entry)
	{
		Entry = &Entries.AddDefaulted_GetRef();
		Entry->Place = Place;
	}
	const int32 Before = Entry->Points;
	Entry->Points = Data.Add(Before, Delta);
	if (Data.TierFor(Entry->Points) != Data.TierFor(Before))
	{
		UE_LOG(LogGamer, Log, TEXT("Reputation: %s is now tier %d (%d points)"), *Place.ToString(), Data.TierFor(Entry->Points), Entry->Points);
	}
	GetOwner()->ForceNetUpdate();
	return Entry->Points;
}

int32 UGamerReputationComponent::AwardReputation(FName Place, EGamerReputationSource Source)
{
	return AddReputation(Place, GetData().GainFor(Source));
}

void UGamerReputationComponent::WriteSaveState(FGamerSaveRecord& Out) const
{
	TArray<FGamerSaveRecord> Records;
	for (const FGamerReputationEntry& Entry : Entries)
	{
		FGamerSaveRecord Record;
		Record.SetName(TEXT("place"), Entry.Place);
		Record.SetInt(TEXT("points"), Entry.Points);
		Records.Add(Record);
	}
	Out.SetRecords(TEXT("places"), Records);
}

void UGamerReputationComponent::ReadSaveState(const FGamerSaveRecord& In)
{
	const FGamerReputationData& Data = GetData();
	Entries.Reset();
	for (const FGamerSaveRecord& Record : In.GetRecords(TEXT("places")))
	{
		FGamerReputationEntry Entry;
		Entry.Place = Record.GetName(TEXT("place"));
		// Places the table no longer knows are kept, so a data mistake does not erase progress.
		Entry.Points = Record.GetInt(TEXT("points"));
		if (Data.bLoaded)
		{
			Entry.Points = Data.Add(Entry.Points, 0);
		}
		if (!Entry.Place.IsNone())
		{
			Entries.Add(Entry);
		}
	}
	if (GetOwner()) { GetOwner()->ForceNetUpdate(); }
}

#if !UE_BUILD_SHIPPING
namespace
{
	/** Test command: changes the reputation of every player in this world (host/server only). */
	FAutoConsoleCommandWithWorldAndArgs GamerReputationCommand(
		TEXT("gamer.Reputation"),
		TEXT("gamer.Reputation <place_id> <delta>: change and show reputation (server)"),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const AGameStateBase* GameState = World ? World->GetGameState() : nullptr;
			if (Args.Num() < 2 || !GameState || World->GetNetMode() == NM_Client)
			{
				UE_LOG(LogGamer, Warning, TEXT("Usage (server only): gamer.Reputation <place_id> <delta>"));
				return;
			}
			const FName Place(*Args[0]);
			for (APlayerState* Player : GameState->PlayerArray)
			{
				if (UGamerReputationComponent* Reputation = Player ? Player->FindComponentByClass<UGamerReputationComponent>() : nullptr)
				{
					const int32 Points = Reputation->AddReputation(Place, FCString::Atoi(*Args[1]));
					UE_LOG(LogGamer, Log, TEXT("Reputation: %s at %s: %d points, tier %d"),
						*Player->GetPlayerName(), *Place.ToString(), Points, Reputation->GetTier(Place));
				}
			}
		}));
}
#endif
