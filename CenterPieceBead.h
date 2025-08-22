#pragma once
#include "RosaryBead.h"

class CenterPieceBead :	public RosaryBead
{
public:
	CenterPieceBead(PrayerManager* NewManager);
	virtual ~CenterPieceBead(void);

	virtual void SetBeadLocation(const CRect& NewLocation);

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;
private:
	void Dispose();

	CPoint TriangleTop, TriangleBottomLeft, TriangleBottomRight;

	POINT* PointArray;
	HRGN DrawRegion;
};