#include "Prayer.h"
#include "RosaryBead.h"

#pragma once

struct SingularState {
	Prayer* Prayer_Current;
	//add more fields here for future use
};

class MultiStateDescriptor
{
public:
	MultiStateDescriptor(void);
	virtual ~MultiStateDescriptor(void);

	virtual unsigned short GetCurrentStatePosition();
	virtual SingularState GetCurrentState();
	virtual unsigned short GetTotalStates();

	virtual SingularState AdvanceCurrentState();
	virtual SingularState DecreaseCurrentState();
	virtual SingularState ResetCurrentStateBegin();
	virtual SingularState ResetCurrentStateEnd();

private:

	virtual bool AddState(SingularState& NewState);
	virtual bool AddState(Prayer* NewPrayer, RosaryBead* NewBead);

protected:

	vector<SingularState> StateStore;
	vector<SingularState>::iterator StateItr;

	static const SingularState NullState;
};
