#include "StdAfx.h"
#include "MultiStateDescriptor.h"

const SingularState MultiStateDescriptor::NullState = {0};

MultiStateDescriptor::MultiStateDescriptor(void)
{
}

MultiStateDescriptor::~MultiStateDescriptor(void)
{
}


unsigned short MultiStateDescriptor::GetCurrentStatePosition() {
	return this->StateItr - this->StateStore.begin();
}

SingularState MultiStateDescriptor::GetCurrentState() {
	return *(this->StateItr);
}

unsigned short MultiStateDescriptor::GetTotalStates() {
	return StateStore.size();
}

SingularState MultiStateDescriptor::AdvanceCurrentState() {
	if ((this->StateItr + 1) != this->StateStore.end()) {
		return *(++this->StateItr);
	}
	return MultiStateDescriptor::NullState;
}
SingularState MultiStateDescriptor::DecreaseCurrentState() {
	if ((this->StateItr - 1) != this->StateStore.begin()) {
		return *(--this->StateItr);
	}
	return MultiStateDescriptor::NullState;
}
SingularState MultiStateDescriptor::ResetCurrentStateBegin() {
	if (this->StateStore.size() > 0) {
		this->StateItr = this->StateStore.begin();
		return *(this->StateItr);
	}
	return MultiStateDescriptor::NullState;
}

SingularState MultiStateDescriptor::ResetCurrentStateEnd() {
	if (this->StateStore.size() > 0) {
		this->StateItr = this->StateStore.end() - 1;
		return *(this->StateItr);
	}
	return MultiStateDescriptor::NullState;
}

bool MultiStateDescriptor::AddState(SingularState& NewState) {
	this->StateStore.push_back(NewState);
	return true;
}
bool MultiStateDescriptor::AddState(Prayer* NewPrayer, RosaryBead* NewBead) {
	SingularState AddBuffer = {NewPrayer};
	return AddState(AddBuffer);
}