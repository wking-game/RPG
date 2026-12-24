#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GamerReputation.h"
#include "GamerSaveable.h"
#include "GamerReputationComponent.generated.h"

USTRUCT()
struct FGamerReputationEntry
{
	GENERATED_BODY()

	UPROPERTY()
	FName Place;

	UPROPERTY()
	int32 Points = 0;
};

/**
 * Reputation of one player at each place (docs/32 13.2). Sits on the player state, so it survives death and pawn changes.
 * Server-authoritative; replicated to the owner and saved per player (key "reputation").
 * Nothing awards it yet: deliveries, quests and bounties call AwardReputation once those systems exist.
 * Test in a running game (host, not in shipping builds): gamer.Reputation <place_id> <delta>
 */
UCLASS(ClassGroup = (Gamer))
class GAMER_API UGamerReputationComponent : public UActorComponent, public IGamerSaveable
{
	GENERATED_BODY()

public:
	UGamerReputationComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// IGamerSaveable
	virtual FString GetSaveKey() const override { return TEXT("reputation"); }
	virtual void WriteSaveState(FGamerSaveRecord& Out) const override;
	virtual void ReadSaveState(const FGamerSaveRecord& In) override;

	/** The reputation table (loaded once on first use). */
	static const FGamerReputationData& GetData();

	// --- Queries (server and owning client) ---

	int32 GetPoints(FName Place) const;
	int32 GetTier(FName Place) const;

	// --- Server ---

	/** Changes the points at a known place. Returns the new points; unknown places and clients change nothing. */
	int32 AddReputation(FName Place, int32 Delta);
	/** Adds the gain that reputation.json lists for this source. */
	int32 AwardReputation(FName Place, EGamerReputationSource Source);

private:
	UPROPERTY(Replicated)
	TArray<FGamerReputationEntry> Entries;
};
