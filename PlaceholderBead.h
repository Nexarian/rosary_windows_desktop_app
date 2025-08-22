#pragma once
#include "RosaryBead.h"

class PlaceholderBead :	public RosaryBead
{
public:
	PlaceholderBead(PrayerManager* NewManager);
	virtual ~PlaceholderBead(void);

	virtual void SetBeadLocation(const CRect& NewLocation);

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;
};
