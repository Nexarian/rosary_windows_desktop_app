#pragma once

#include "BeadNode.h"
#include <list>
#include <vector>

using namespace std;

typedef BeadNode* BeadNodePtr;
typedef vector<BeadNodePtr> BeadNodeCollection;
typedef BeadNodeCollection::iterator BeadNodeCollectionItr;
typedef BeadNodeCollection::const_iterator BeadNodeCollectionCItr;

typedef RosaryBead* BeadPtr;
typedef list<BeadPtr> BeadCollection;
typedef BeadCollection::iterator BeadCollectionItr;
typedef BeadCollection::const_iterator BeadCollectionCItr;


class BeadManager
{
public:
	BeadManager(void);
	virtual ~BeadManager(void);

	BeadManager* AppendManager(BeadManager* TargetManager);

	unsigned long GetBeadCount() const;

	bool SelectBead(const BeadPtr BeadToSelect);

	void EraseEverything(bool EraseInternalNodes);

	//This needs to have two functions currently:
	//Maintain a dictionary of the various types of beads that exist so that it can manage typeids
	//Keep track of what bead is currently selected, what type it is, and what prayer is associated with it

	void AddExistingRosaryBead(BeadPtr NewBead);
	void DeleteExistingRosaryBead(BeadPtr DeleteBead);
	void DeleteExistingRosaryBead(unsigned long BeadIndex);

	BeadPtr ResetBeadItrBegin();
	BeadPtr ResetBeadItrEnd();

	BeadPtr NextBead();
	BeadPtr PreviousBead();

	BeadPtr NextOurFatherBead(BeadPtr CurrentBead = NULL);
	BeadPtr PreviousOurFatherBead(BeadPtr CurrentBead = NULL);

	BeadNodePtr GetBead(BeadPtr SearchBead);
	BeadNodePtr GetBead(unsigned long BeadIndex);

private:

	void DeleteExistingRosaryBead(BeadNodePtr DeletePtr);
	void ClearMetrics();

	BeadNodePtr GetNewNode();

	BeadNodePtr RootBead;
	BeadNodePtr EndBead;
	BeadNodePtr LastBeadAccessed;

	unsigned long InternalSize;
};
