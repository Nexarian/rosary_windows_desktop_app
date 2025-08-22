#include "StdAfx.h"
#include "BeadManager.h"

BeadManager::BeadManager(void) {
	this->ClearMetrics();
}

BeadManager::~BeadManager(void) {
	this->EraseEverything(false);
}

BeadManager* BeadManager::AppendManager(BeadManager* TargetManager) {
	if (nullptr == TargetManager) {
		return this;
	}

	BeadNodePtr CurrentNode = TargetManager->RootBead;

	while (nullptr != CurrentNode) {
		AddExistingRosaryBead(CurrentNode->GetInternalBead());
		CurrentNode = CurrentNode->GetNextBead();
	}

	return this;
}

unsigned long BeadManager::GetBeadCount() const {
	return this->InternalSize;
}

void BeadManager::ClearMetrics() {
	this->InternalSize = 0;
	this->RootBead = NULL;
	this->EndBead = NULL;
	this->LastBeadAccessed = NULL;
}

//This function returns whether or not selection was successful
bool BeadManager::SelectBead(const BeadPtr BeadToSelect) {
	if (BeadToSelect == NULL || BeadToSelect->GetBeadType() == Placeholder) return false; //waste of time to do otherwise

	BeadNodePtr CurrentNode = RootBead;

	while (nullptr != CurrentNode) {

		BeadPtr CurrentBead = CurrentNode->GetInternalBead();

		//placeholder beads cannot be selected
		if (nullptr != CurrentBead && CurrentBead->GetBeadType() != Placeholder) {
			if (*CurrentNode->GetInternalBead() != *BeadToSelect) {
				CurrentBead->SetBeadSelected(false);
				continue;
			}
			//we've found the bead we're looking for, now select it
			CurrentBead->SetBeadSelected(true);
			return true;
		}

		CurrentNode = CurrentNode->GetNextBead();
	}

	return false;
}

void BeadManager::EraseEverything(bool EraseInternalNodes) {
	BeadNodePtr CurrentNode = RootBead, NextNode;

	//because we have access to the master list of nodes, we can delete all of these without problems and ignore links
	if (EraseInternalNodes) {
		while (nullptr != CurrentNode) {
			NextNode = CurrentNode->GetNextBead();
			delete CurrentNode->GetInternalBead();
			delete CurrentNode;
			CurrentNode = NextNode;
		}
	}
	else {
		while (nullptr != CurrentNode) {
			NextNode = CurrentNode->GetNextBead();
			delete CurrentNode;
			CurrentNode = NextNode;
		}
	}
	//clear out all the internal variables like InternalSize, first node, etc
	this->ClearMetrics();
}

void BeadManager::AddExistingRosaryBead(BeadPtr NewBead) {
	if (nullptr != NewBead) {
		BeadNodePtr NewNode = GetNewNode();

		if (nullptr != NewNode) {
			NewNode->SetInternalBead(NewBead);
			NewBead->SetBeadIndex(NewNode->GetBeadIndex());
		}
	}
}

//this always inserts a bead at the end
BeadNodePtr BeadManager::GetNewNode() {
	BeadNodePtr NewNode = new BeadNode();
	if (nullptr != NewNode) {
		if (0 < this->InternalSize) { //there is at least one bead already in the list
			NewNode->SetPreviousBead(this->EndBead);
			if (nullptr != this->EndBead) {
				this->EndBead->SetNextBead(NewNode);
			}
		}
		else { //this is the first new bead
			this->RootBead = NewNode;
		}
		NewNode->SetBeadIndex(this->InternalSize++);
		this->EndBead = NewNode;
	}
	else {
		//Place for memory error exception(s)
	}
	return NewNode;
}

void BeadManager::DeleteExistingRosaryBead(BeadPtr DeleteBead) {
	if (nullptr != DeleteBead) {
		this->DeleteExistingRosaryBead(this->GetBead(DeleteBead));
	}
}
void BeadManager::DeleteExistingRosaryBead(unsigned long BeadIndex) {
	//in theory we'd check for a null pointer here, but the overloaded version does this already, no point in redundancy :)
	this->DeleteExistingRosaryBead(this->GetBead(BeadIndex));
}

void BeadManager::DeleteExistingRosaryBead(BeadNodePtr DeletePtr) {
	if (this->InternalSize > 0 && nullptr != DeletePtr) {
		BeadNodePtr LocalPrevNode = DeletePtr->GetPreviousBead(), LocalNextNode = DeletePtr->GetNextBead();
		
		if (nullptr == LocalPrevNode) {
			//we're deleting the root
			this->RootBead = NULL;
		}
		else {
			LocalPrevNode->SetNextBead(LocalNextNode);
		}
		
		if (nullptr == LocalNextNode) {
			//we're deleting the end node
			this->EndBead = NULL;
		}
		else {
			LocalNextNode->SetPreviousBead(LocalPrevNode);
		}

		this->InternalSize--;

		delete DeletePtr->GetInternalBead();
		delete DeletePtr;
	}
}

BeadPtr BeadManager::NextOurFatherBead(BeadPtr CurrentBead) {
	BeadNodePtr StartingPoint;

	if (nullptr != CurrentBead) {
		StartingPoint = this->GetBead(CurrentBead);
	}
	else if (nullptr != this->LastBeadAccessed) {
		StartingPoint = this->LastBeadAccessed;
	}
	else {
		StartingPoint = this->RootBead;
	}

	BeadPtr BeadBuffer = NULL;

	while (nullptr != StartingPoint) {

		BeadBuffer = StartingPoint->GetInternalBead();

		if (nullptr != BeadBuffer && BeadBuffer->GetBeadType() == DecadeDelimiter) {
			return BeadBuffer;
		}

		StartingPoint = StartingPoint->GetNextBead();
	}
	return NULL;
}
BeadPtr BeadManager::PreviousOurFatherBead(BeadPtr CurrentBead) {
	BeadNodePtr StartingPoint;

	if (nullptr != CurrentBead) {
		StartingPoint = this->GetBead(CurrentBead);
	}
	else if (nullptr != this->LastBeadAccessed) {
		StartingPoint = this->LastBeadAccessed;
	}
	else {
		StartingPoint = this->RootBead;
	}

	BeadPtr BeadBuffer = NULL;

	while (nullptr != StartingPoint) {

		BeadBuffer = StartingPoint->GetInternalBead();

		if (nullptr != BeadBuffer && BeadBuffer->GetBeadType() == DecadeDelimiter) {
			return BeadBuffer;
		}

		StartingPoint = StartingPoint->GetPreviousBead();
	}
	return NULL;
}

BeadPtr BeadManager::NextBead() {
	if (nullptr != this->LastBeadAccessed) {
		BeadNodePtr BeadBuffer = this->LastBeadAccessed->GetNextBead();
		if (nullptr != BeadBuffer) {
			this->LastBeadAccessed = BeadBuffer;
			return BeadBuffer->GetInternalBead();
		}
	}
	//we either reached the end of the bead iterator hasn't been accessed
	return NULL;
}

BeadPtr BeadManager::PreviousBead() {
	if (nullptr != this->LastBeadAccessed) {
		BeadNodePtr BeadBuffer = this->LastBeadAccessed->GetPreviousBead();
		if (nullptr != BeadBuffer) {
			this->LastBeadAccessed = BeadBuffer;
			return BeadBuffer->GetInternalBead();
		}
	}
	return NULL;
}

BeadPtr BeadManager::ResetBeadItrBegin() {
	this->LastBeadAccessed = this->RootBead;
	if (nullptr != this->LastBeadAccessed) {
		return this->LastBeadAccessed->GetInternalBead();
	}
	return NULL;
}

BeadPtr BeadManager::ResetBeadItrEnd() {
	this->LastBeadAccessed = this->EndBead;
	if (nullptr != this->LastBeadAccessed) {
		return this->LastBeadAccessed->GetInternalBead();
	}
	return NULL;
}

BeadNodePtr BeadManager::GetBead(BeadPtr SearchBead) {
	if (nullptr != SearchBead) {
		BeadNodePtr CurrentNode = this->RootBead;

		while (nullptr != CurrentNode) {
			if (*SearchBead == *CurrentNode->GetInternalBead()) {
				return CurrentNode;
			}
			CurrentNode = CurrentNode->GetNextBead();
		}
	}
	//haven't found anything
	return NULL;
}


BeadNodePtr BeadManager::GetBead(unsigned long BeadIndex) {
	BeadNodePtr CurrentNode = this->RootBead;
	unsigned long CurrentIndex = 0;

	while (nullptr != CurrentNode) {
		if (CurrentIndex == BeadIndex) {
			if (CurrentNode->GetBeadIndex() == CurrentIndex) {
				return CurrentNode;
			}
			else {
				//data corruption going on, this is bad!
			}
		}
		CurrentNode = CurrentNode->GetNextBead();
		CurrentIndex++;
	}
	//haven't found anything
	return NULL;
}