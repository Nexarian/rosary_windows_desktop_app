#pragma once

#include "RosaryBead.h"

class BeadNode
{
public:
	BeadNode(void);
	virtual ~BeadNode(void);

	unsigned long GetBeadIndex() const;
	void SetBeadIndex(unsigned long NewIndex);

	BeadNode* GetNextBead() const;
	BeadNode* GetPreviousBead() const;
	RosaryBead* GetInternalBead() const;

	void SetNextBead(BeadNode* NextBead);
	void SetPreviousBead(BeadNode* PrevBead);
	void SetInternalBead(RosaryBead* NewBead);

private:
	unsigned long BeadIndex;

	BeadNode* NextNode;
	BeadNode* PreviousNode;

	RosaryBead* InternalRosaryBead;
};
