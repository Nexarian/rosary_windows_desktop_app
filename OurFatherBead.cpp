#include "StdAfx.h"
#include "OurFatherBead.h"

double OurFatherBead::DrawFactor = 12;

OurFatherBead::OurFatherBead(PrayerManager* NewManager) : RosaryBead(NewManager)
{

}

OurFatherBead::~OurFatherBead(void)
{
}

void OurFatherBead::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;

	const int NumberSides = 4, TopRightIndex = 0, BottomLeftIndex = 2; //rectangles have 4 sides :)

	std::vector<POINT> RectanglePoints = GetRegularPolygonPoints(NumberSides, DrawFactor, CPoint(NewLocation.left, NewLocation.top));

	if (RectanglePoints.size() == NumberSides) {
		//The first is the top right of the rectangle
		BeadDrawing.right = LONG(RectanglePoints[TopRightIndex].x * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
		BeadDrawing.top = LONG(RectanglePoints[TopRightIndex].y * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));

		//The second-to-last is the bottom left of the rectangle
		BeadDrawing.left = LONG(RectanglePoints[BottomLeftIndex].x * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
		BeadDrawing.bottom = LONG(RectanglePoints[BottomLeftIndex].y * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));
	}
	else {
		//Something has gone horribly wrong here!!!
	}
}

BeadType OurFatherBead::GetBeadType() const {
	return DecadeDelimiter;
}

void OurFatherBead::DrawBead(HDC DrawDC) {
	HGDIOBJ OldBrush, OldPen;

	if (this->Highlighted) {
		OldBrush = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetGreenBrush());
		OldPen = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetGreenPen());
	}
	else if (this->Selected) {
		OldBrush = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetBlackBrush());
		OldPen = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetBlackPen());
	}
	else {
		OldBrush = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetYellowBrush());
		OldPen = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetYellowPen());
	}

	Rectangle(DrawDC, BeadDrawing.left, BeadDrawing.top, BeadDrawing.right, BeadDrawing.bottom);

	SelectObject(DrawDC, OldPen);
	SelectObject(DrawDC, OldBrush);
}

bool OurFatherBead::DetectIntersect(const CPoint& CandidatePoint) const {
	return BeadDrawing.PtInRect(CandidatePoint) == TRUE;
}