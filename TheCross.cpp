#include "StdAfx.h"
#include "TheCross.h"

const double HalfBeamWidthMultiplier = 1.0 / 7.0;
const double FullBeamWidthMultipler = 2.0 / 7.0;
const double TopBeamLocMultiplier = 1.0 / 4.0;

TheCross::TheCross(PrayerManager* NewManager) : RosaryBead(NewManager)
{

}

TheCross::~TheCross(void)
{

}

BeadType TheCross::GetBeadType() const {
	return Cross;
}

void TheCross::SetBeadLocation(const CRect& NewLocation) {
	this->BeadLocation = NewLocation;

	//figure out the center x-coordinate
	int CenterX = (this->BeadLocation.left + this->BeadLocation.right) / 2;
	//calculate half the width of the central support beam (1/7 of the total, the total width is therefore 2/7)
	int HalfBeamWidth = int(ceil(HalfBeamWidthMultiplier * double(BeadLocation.Width())));
	int FullBeamWidth = int(ceil(FullBeamWidthMultipler * double(BeadLocation.Width())));

	//draw the vertical support beam
	MainBeam.left = CenterX - HalfBeamWidth;
	MainBeam.top = this->BeadLocation.top;
	MainBeam.right = CenterX + HalfBeamWidth;
	MainBeam.bottom = this->BeadLocation.bottom;

	//draw the horizontal crossbeam
	int TopOfHorzBeam = int(ceil(TopBeamLocMultiplier * double(this->BeadLocation.Height())));
	int AbsoluteHorzBeamTop = this->BeadLocation.top + TopOfHorzBeam;

	TransverseBeam.left = this->BeadLocation.left;
	TransverseBeam.top = AbsoluteHorzBeamTop;
	TransverseBeam.right = this->BeadLocation.right;
	TransverseBeam.bottom = AbsoluteHorzBeamTop + FullBeamWidth;
}

void TheCross::DrawBead(HDC DrawDC) {
	//draw a scaled version of the cross with proportions that seem reasonable
	HBRUSH DrawBrush;
	HPEN DrawPen;

	//a proper cross should be brown
	if (this->Highlighted) {
		DrawPen = CommonGDIGraphics::GetWhitePen();
		DrawBrush = CommonGDIGraphics::GetWhiteBrush();
	}
	else if (this->Selected) {
		DrawPen = CommonGDIGraphics::GetBlackPen();
		DrawBrush = CommonGDIGraphics::GetBlackBrush();
	}
	else {
		COLORREF BrownColor = RGB(185, 122, 87);
		DrawPen = ::CreatePen(PS_SOLID, 1, BrownColor);
		LOGBRUSH BrushStruct;
		BrushStruct.lbColor = BrownColor;
		BrushStruct.lbStyle = BS_SOLID;
		DrawBrush = ::CreateBrushIndirect(&BrushStruct);
	}

	HGDIOBJ OldBrush = SelectObject(DrawDC, (HGDIOBJ)DrawBrush);
	HGDIOBJ OldPen = SelectObject(DrawDC, (HGDIOBJ)DrawPen);

	Rectangle(DrawDC, MainBeam.left, MainBeam.top, MainBeam.right, MainBeam.bottom);
	Rectangle(DrawDC, TransverseBeam.left, TransverseBeam.top, TransverseBeam.right, TransverseBeam.bottom);

	SelectObject(DrawDC, OldPen);
	SelectObject(DrawDC, OldBrush);

	if (!this->Highlighted && !this->Selected) {
		DeleteObject((HGDIOBJ)DrawPen);
		DeleteObject((HGDIOBJ)DrawBrush);
	}
}

bool TheCross::DetectIntersect(const CPoint& CandidatePoint) const {
	return MainBeam.PtInRect(CandidatePoint) || TransverseBeam.PtInRect(CandidatePoint);
}