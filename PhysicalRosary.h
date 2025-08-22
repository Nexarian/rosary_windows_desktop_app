#pragma once

#include "BeadManager.h"
#include <Graphics.h>

class PhysicalRosary
{
public:
	PhysicalRosary(void);
	PhysicalRosary(PrayerManager* Prayers);
	virtual ~PhysicalRosary(void);

	void DrawPhysicalRosary(HDC DrawDC, CRect& LocationSpec);

	BeadManager* const GetRosaryBeads();
	void SetRosaryPrayers(PrayerManager* const Prayers);

private:
	bool FirstDraw;
	CRect LastDrawLocation;

	void PopulateRosaryBeads(CRect& LocationBoundary);
	std::vector<POINT> CreateLinePoints(POINT StartPoint, POINT EndPoint, std::vector<POINT>* VectToAppend);

	void ClearRosaryBeads();

	BeadManager RosaryBeads;
	PrayerManager* RosaryPrayers;
};
