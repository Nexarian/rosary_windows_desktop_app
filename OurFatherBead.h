#pragma once

#include "RosaryBead.h"

class OurFatherBead : public RosaryBead
{
public:
	OurFatherBead(PrayerManager* NewManager);
	virtual ~OurFatherBead(void);

	virtual void SetBeadLocation(const CRect& NewLocation);

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;

private:
	static double DrawFactor;
	CRect BeadDrawing;
};
