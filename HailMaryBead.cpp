#include "StdAfx.h"
#include "HailMaryBead.h"

double HailMaryBead::DrawFactor = 9.0;

HailMaryBead::HailMaryBead(PrayerManager* NewManager) : RosaryBead(NewManager)
{
}

HailMaryBead::~HailMaryBead(void)
{
}

void HailMaryBead::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;

	this->BeadDrawing.top = LONG(this->BeadLocation.top - DrawFactor * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));
	this->BeadDrawing.left = LONG(this->BeadLocation.left - DrawFactor * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
	this->BeadDrawing.right = LONG(this->BeadLocation.right + DrawFactor * DimensionalScaleFactors(DIMENSIONAL_X_FACTOR));
	this->BeadDrawing.bottom = LONG(this->BeadLocation.bottom + DrawFactor * DimensionalScaleFactors(DIMENSIONAL_Y_FACTOR));
}

BeadType HailMaryBead::GetBeadType() const {
	return MainDecade;
}

void HailMaryBead::DrawBead(HDC DrawDC) {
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
		OldBrush = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetRedBrush());
		OldPen = SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetRedPen());
	}

	Ellipse(DrawDC, this->BeadDrawing.left, this->BeadDrawing.top, this->BeadDrawing.right, this->BeadDrawing.bottom);

	SelectObject(DrawDC, (HGDIOBJ)OldPen);
	SelectObject(DrawDC, (HGDIOBJ)OldBrush);
}

bool HailMaryBead::DetectIntersect(const CPoint& CandidatePoint) const {
	//use the standard euclidian distance formula, because this is a circle
	return (sqrt(pow(CandidatePoint.x - this->BeadLocation.left, 2.0) + pow(CandidatePoint.y - this->BeadLocation.top, 2.0)) <= DrawFactor);
}