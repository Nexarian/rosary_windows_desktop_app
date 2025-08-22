#include "StdAfx.h"
#include "RosaryBead.h"

RosaryBead::RosaryBead(PrayerManager* NewManager) {
	this->Selected = false;
	this->Highlighted = false;
	this->SetPrayerManager(NewManager);
	this->DimensionalScaleFactors.Redimension(1, false, DIMENSIONAL_MAX_FACTOR);
}

RosaryBead::~RosaryBead(void) {

}

CRect RosaryBead::GetBeadLocation() const {
	return this->BeadLocation;
}

void RosaryBead::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;
}

bool RosaryBead::GetBeadSelected() const {
	return this->Selected;
}
void RosaryBead::SetBeadSelected(bool NewSelected) {
	this->Selected = NewSelected;
}

bool RosaryBead::GetBeadHighlight() const {
	return this->Highlighted;
}
void RosaryBead::SetBeadHighlight(bool NewHighlight) {
	this->Highlighted = NewHighlight;
}

unsigned long RosaryBead::GetBeadIndex() const {
	return this->BeadIndex;
}
void RosaryBead::SetBeadIndex(unsigned long NewIndex) {
	this->BeadIndex = NewIndex;
}

PrayerManager* RosaryBead::GetPrayerManager() const {
	return this->LocalPrayerManager;
}
void RosaryBead::SetPrayerManager(PrayerManager* NewManager) {
	this->LocalPrayerManager = NewManager;
}

double RosaryBead::GetDimensionalScaleFactor(DimensionalFactor DestDim) {
	return DimensionalScaleFactors(DestDim);
}
void RosaryBead::SetDimensionalScaleFactor(DimensionalFactor DestDim, double ScaleFactor) {
	DimensionalScaleFactors(DestDim) = ScaleFactor;
}

BeadType RosaryBead::GetBeadType() const {
	return NoType;
}

RosaryBead& RosaryBead::operator=(const RosaryBead& CopyBead) {
	if (*this != CopyBead) {

	}
	return *this;
}

bool RosaryBead::operator==(const RosaryBead& CompareBead) {
	return (this->BeadIndex == CompareBead.BeadIndex) &&
		(this->Selected == CompareBead.Selected) &&
		(this->Highlighted == CompareBead.Highlighted) &&
		(this->BeadLocation == CompareBead.BeadLocation);
}

bool RosaryBead::operator!=(const RosaryBead& CompareBead) {
	return !(*this == CompareBead);
}

bool RosaryBead::DetectIntersect(const CPoint& CandidatePoint) const {
	return false;
}

void RosaryBead::DrawBead(HDC DrawDC) {

}