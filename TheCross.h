#pragma once

#include "RosaryBead.h"

class TheCross : public RosaryBead
{
public:
	TheCross(PrayerManager* NewManager);
	virtual ~TheCross(void);

	virtual void SetBeadLocation(const CRect& NewLocation);

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;

private:
	CRect MainBeam;
	CRect TransverseBeam;
};
