#include "StdAfx.h"
#include "BeadNode.h"

BeadNode::BeadNode(void)
{
	this->BeadIndex = 0;
	this->PreviousNode = NULL;
	this->NextNode = NULL;
	this->InternalRosaryBead = NULL;
}
BeadNode::~BeadNode(void)
{

}
unsigned long BeadNode::GetBeadIndex() const {
	return this->BeadIndex;
}
void BeadNode::SetBeadIndex(unsigned long NewIndex) {
	this->BeadIndex = NewIndex;
}
BeadNode* BeadNode::GetNextBead() const {
	return this->NextNode;
}
BeadNode* BeadNode::GetPreviousBead() const {
	return this->PreviousNode;
}
RosaryBead* BeadNode::GetInternalBead() const {
	return this->InternalRosaryBead;
}
void BeadNode::SetNextBead(BeadNode* NextBead) {
	this->NextNode = NextBead;
}
void BeadNode::SetPreviousBead(BeadNode* PrevBead) {
	this->PreviousNode = PrevBead;
}
void BeadNode::SetInternalBead(RosaryBead* NewBead) {
	this->InternalRosaryBead = NewBead;
}