#include "StdAfx.h"
#include "CenterPieceBead.h"

CenterPieceBead::CenterPieceBead(PrayerManager* NewManager) : RosaryBead(NewManager)
{
	this->PointArray = NULL;
	this->DrawRegion = 0;
}

CenterPieceBead::~CenterPieceBead(void)
{
	this->Dispose();
}

void CenterPieceBead::Dispose() {
	if (PointArray != NULL) {
		delete [] PointArray;
		PointArray = NULL;
	}
	if (this->DrawRegion != 0) {
		DeleteObject(this->DrawRegion);
		this->DrawRegion = 0;
	}
}

void CenterPieceBead::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;

	const int NumberSides = 3; //rectangles have 4 sides :)

	std::vector<POINT> TrianglePoints = GetRegularPolygonPoints(NumberSides, 15.0, CPoint(this->BeadLocation.left, this->BeadLocation.top));

	TriangleTop.x = LONG(TrianglePoints[0].x * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
	TriangleTop.y = LONG(TrianglePoints[0].y * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));

	TriangleBottomLeft.x = LONG(TrianglePoints[1].x * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
	TriangleBottomLeft.y = LONG(TrianglePoints[1].y * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));

	TriangleBottomRight.x = LONG(TrianglePoints[2].x * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
	TriangleBottomRight.y = LONG(TrianglePoints[2].y * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));

	this->Dispose();

	this->PointArray = new POINT[NumberSides];

	this->PointArray[0] = TriangleTop;
	this->PointArray[1] = TriangleBottomLeft;
	this->PointArray[2] = TriangleBottomRight;

	this->DrawRegion = CreatePolygonRgn(this->PointArray, NumberSides, WINDING);
}

BeadType CenterPieceBead::GetBeadType() const {
	return CenterPiece;
}

void CenterPieceBead::DrawBead(HDC DrawDC) {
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
		OldBrush = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetWhiteBrush());
		OldPen = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetWhitePen());
	}

	PaintRgn(DrawDC, this->DrawRegion);

	SelectObject(DrawDC, OldPen);
	SelectObject(DrawDC, OldBrush);
}

bool CenterPieceBead::DetectIntersect(const CPoint& CandidatePoint) const {
	return PtInRegion(this->DrawRegion, CandidatePoint.x, CandidatePoint.y) == TRUE;
}

/*
double TriangleArea(const CPoint& A, const CPoint& B, const CPoint& C) const;
double CenterPieceBead::TriangleArea(const CPoint& A, const CPoint& B, const CPoint& C) const {
	//General cartesian area of a triangle theroem
	return 0.5 * fabs((double(A.x) - double(C.x))*(double(B.y) - double(A.y)) - (double(A.x) - double(B.x))*(double(C.y) - double(A.y)));
}
bool CenterPieceBead::DetectIntersect(const CPoint& CandidatePoint) const {
	//Sum up all the areas and compare to the area of the original triangle
	double ABC = TriangleArea(this->TriangleTop, this->TriangleBottomLeft, this->TriangleBottomRight);

	double PAB = TriangleArea(CandidatePoint, this->TriangleTop, this->TriangleBottomLeft);
	double PBC = TriangleArea(CandidatePoint, this->TriangleBottomLeft, this->TriangleBottomRight);
	double PAC = TriangleArea(CandidatePoint, this->TriangleTop, this->TriangleBottomRight);

	//Check if any are 0, but try to compensate for round-off error
	return fabs(ABC - (PAB + PBC + PAC)) < 0.0000001;
}
*/

