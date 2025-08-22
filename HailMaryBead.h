#pragma once

#include "RosaryBead.h"

class HailMaryBead : public RosaryBead
{
public:
	HailMaryBead(PrayerManager* NewManager);
	virtual ~HailMaryBead(void);

	virtual void SetBeadLocation(const CRect& NewLocation);

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;

private:
	static double DrawFactor;
	CRect BeadDrawing;
};
