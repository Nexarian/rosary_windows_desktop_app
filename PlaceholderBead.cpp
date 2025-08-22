#include "StdAfx.h"
#include "PlaceholderBead.h"

PlaceholderBead::PlaceholderBead(PrayerManager* NewManager) : RosaryBead(NewManager)
{
}

PlaceholderBead::~PlaceholderBead(void)
{
}


void PlaceholderBead::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;
}

BeadType PlaceholderBead::GetBeadType() const {
	return Placeholder;
}

void PlaceholderBead::DrawBead(HDC DrawDC) {
	//nothing
}

bool PlaceholderBead::DetectIntersect(const CPoint& CandidatePoint) const {
	return false;
}
