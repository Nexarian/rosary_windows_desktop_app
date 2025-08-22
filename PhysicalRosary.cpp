#include "StdAfx.h"
#include <Main.h>
#include "PhysicalRosary.h"
#include "HailMaryBead.h"
#include "OurFatherBead.h"
#include "TheCross.h"
#include "CenterPieceBead.h"
#include "PlaceholderBead.h"

PhysicalRosary::PhysicalRosary(void) {
	this->FirstDraw = true;
}

PhysicalRosary::PhysicalRosary(PrayerManager* Prayers)
{
	this->FirstDraw = true;
	this->RosaryPrayers = Prayers;
}

PhysicalRosary::~PhysicalRosary(void)
{
	ClearRosaryBeads();
}

BeadManager* const PhysicalRosary::GetRosaryBeads() {
	return &(this->RosaryBeads);
}

void PhysicalRosary::SetRosaryPrayers(PrayerManager* const Prayers) {
	this->RosaryPrayers = Prayers;
}

#define Approach(ValToChange, Increment, Condition1, Condition2) \
			if (Condition1) {             \
				ValToChange += Increment; \
			}                             \
			else if (Condition2) {        \
				ValToChange -= Increment; \
			}           

std::vector<POINT> PhysicalRosary::CreateLinePoints(POINT StartPoint, POINT EndPoint, std::vector<POINT>* VectToAppend) {

	std::vector<POINT> ReturnPath;

	if (CPoint(StartPoint) == CPoint(EndPoint)) return ReturnPath;

	POINT CurrentLocation = StartPoint;
	POINT LocationBuffer;
	bool Vertical;
	double Slope;

	Vertical = (StartPoint.x == EndPoint.x);
	if (Vertical) { //the line is vertical
		Slope = 0; //don't even waste time calculating
	}
	else {
		Slope = (double)(EndPoint.y - StartPoint.y) / (double)(EndPoint.x - StartPoint.x);
	}
	
	double XCoordBuffer = CurrentLocation.x;
	double YCoordBuffer = CurrentLocation.y;

	do {
		LocationBuffer = CurrentLocation;

		//This first part moves the current point one close to the goal, by 1 x or 1 y coordinate, depending
		//on whether or not the line is vertical... However, you can't just make a jump like that and assume that
		//a single advance in the x direction will only require a single advance in the y direction. Thus,
		//every time we force a move, we have to update to see if the corresponding other direction moves more
		//than this first step is, that's what the while loop at the end of this loop does.
		if (Vertical) {
			Approach(CurrentLocation.y, 1, CurrentLocation.y < EndPoint.y, CurrentLocation.y > EndPoint.y);
		}
		else {

#define LT (CurrentLocation.x < EndPoint.x)
#define GT (CurrentLocation.x > EndPoint.x)

			//move one closer to the goal

			Approach(XCoordBuffer, 1, LT, GT);
			Approach(YCoordBuffer, Slope, LT, GT);

			CurrentLocation.x = (LONG)(XCoordBuffer + (XCoordBuffer < 0 ? -0.5 : 0.5));
			CurrentLocation.y = (LONG)(YCoordBuffer + (YCoordBuffer < 0 ? -0.5 : 0.5));
		}

		long RangeStorage = (long)(Range2D(LocationBuffer, CurrentLocation) + 0.5);

		while (RangeStorage != 1 && RangeStorage != 0) {

			Approach(LocationBuffer.y, 1, LocationBuffer.y < CurrentLocation.y, LocationBuffer.y > CurrentLocation.y);

			RangeStorage = (long)(Range2D(LocationBuffer, CurrentLocation) + 0.5);

			if (VectToAppend != 0) VectToAppend->push_back(LocationBuffer);
			ReturnPath.push_back(LocationBuffer);
		}

		if (VectToAppend != 0) VectToAppend->push_back(CurrentLocation);
 		ReturnPath.push_back(CurrentLocation);

	} while (CPoint(CurrentLocation) != CPoint(EndPoint));

	return ReturnPath;
}

void PhysicalRosary::PopulateRosaryBeads(CRect& LocationBoundary) {

	//draw a bezier curve using the standardized algorithm that requires four points
	POINT P0, P1, P2, P3;
	MultiArray<double> ScaleFactors;
	ScaleFactors.Redimension(1, false, DIMENSIONAL_MAX_FACTOR);

	/*
	//top left
	P1.x = 0;
	P1.y = 0;
	//top right
	P2.x = 1250;
	P2.y = 0;
	//bottom middle 1
	P0.x = 625;
	P0.y = 700;
	//bottom middle 2
	P3 = P0;
	*/

	//top left
	P1.x = LocationBoundary.left;
	P1.y = LocationBoundary.top;
	//top right
	P2.x = LocationBoundary.right;
	P2.y = LocationBoundary.top;
	//bottom middle 1
	P0.x = LocationBoundary.left + LocationBoundary.Width() / 2;
	P0.y = LocationBoundary.bottom;
	//bottom middle 2
	P3 = P0;

	ScaleFactors(DIMENSIONAL_X_FACTOR) = 1.0;//double(LocationBoundary.Width()) / 1250.0;
	ScaleFactors(DIMENSIONAL_Y_FACTOR) = 1.0;//double(LocationBoundary.Height()) / 700.0;

	//calculate the curve using standard bezier curve algorithm
	RosaryBeads.EraseEverything(true);

	int BeadCounter = 0;
	const int TotalBeads = 55;
	const float Incrementer = float(1.0 / TotalBeads); //.018181818;
	CPoint PointBuffer;
	CRect LocationBuffer;
	RosaryBead* NewBead = 0;

	BeadManager MainRosary;

	POINT BezierPointBuffer, PreviousPointBuffer;
	std::vector<POINT> BezierPoints;

	for (double PointLoop = 0.0; PointLoop <= 1.0; PointLoop += Incrementer, ++BeadCounter) {
		BezierPointBuffer.x = LONG(pow(1.0 - PointLoop, 3) * P0.x + 3 * PointLoop * pow(1.0 - PointLoop, 2) * P1.x + 3 * pow(PointLoop, 2) * (1 - PointLoop) * P2.x + pow(PointLoop, 3) * P3.x);
		BezierPointBuffer.y = LONG(pow(1.0 - PointLoop, 3) * P0.y + 3 * PointLoop * pow(1.0 - PointLoop, 2) * P1.y + 3 * pow(PointLoop, 2) * (1 - PointLoop) * P2.y + pow(PointLoop, 3) * P3.y);

		if (BeadCounter > 0) {
			CreateLinePoints(PreviousPointBuffer, BezierPointBuffer, &BezierPoints);
		}
		PreviousPointBuffer = BezierPointBuffer;
	}

	//The idea here is to figure out how many points on the bezier curve we need to skip per bead iteration
	//In order to make the distribution of the beads as even as possible. The problem, is that the result is not
	//guaranteed to be an Integer, so we have to figure out exactly how many times we need to round up, and how many
	//times we need to round down in order to make it so that the average number of bezier curve points "skipped" is
	//equal to the actual decimal value calcuated.
	double StandardPointIncrement = double(BezierPoints.size()) / TotalBeads;
	int IncrementMin = (int)floor(StandardPointIncrement); //Compute the number of "skips" in the array necessary for rounding down.
	int IncrementMax = (int)ceil(StandardPointIncrement); //Compute the number of "skips" in the array necessary if we round up. 
	double PercentageOfMax = DecimalPart(StandardPointIncrement);
	double PercentageOfMin = 1.0 - PercentageOfMax;
	int NumberOfMax = int(TotalBeads * PercentageOfMax + 0.5); //How many times total do we want to round up
	int NumberOfMin = int(TotalBeads * PercentageOfMin + 0.5); //How many times total do we want to round down
	double DistributionOfMax = (double)TotalBeads / NumberOfMax;
	double DistributionOfMin = (double)TotalBeads / NumberOfMin;
	int MaxDistroInt = (int)ceil(DistributionOfMax); //We want to round up every MaxDistroInt beads
	int MinDistroInt = (int)floor(DistributionOfMin); //We want to round down every MinDistroInt beads
	
	int RealAccumulator = 0;
	int BezierPointSizeBuffer = BezierPoints.size(); //Do this only once b/c size() is an O(n) operation!

	for (BeadCounter = 0; BeadCounter <= TotalBeads; ++BeadCounter) {

		PointBuffer = BezierPoints[RealAccumulator];

		//calculate the index of the next bead
		if (MaxDistroInt > MinDistroInt) {
			if (BeadCounter % MaxDistroInt == 0) {
				RealAccumulator += IncrementMax;
			}
			else {
				RealAccumulator += IncrementMin;
			}
		}
		else {
			if (BeadCounter % MinDistroInt == 0) {
				RealAccumulator += IncrementMin;
			}
			else {
				RealAccumulator += IncrementMax;
			}
		}

		if (RealAccumulator >= BezierPointSizeBuffer) {
			RealAccumulator = BezierPointSizeBuffer - 1;
		}

		if (BeadCounter == 0) {
			NewBead = new PlaceholderBead(this->RosaryPrayers);
		}
		else if (BeadCounter == TotalBeads) { //if this is the last bead, make it the centerpiece for purposes of reversing the list
			NewBead = new CenterPieceBead(this->RosaryPrayers);
		}
		else if (BeadCounter % 11 == 0) { //it's an our-father bead
			NewBead = new OurFatherBead(this->RosaryPrayers);
		}
		else {
			NewBead = new HailMaryBead(this->RosaryPrayers);
		}

		if (nullptr != NewBead) {
			LocationBuffer.top = LocationBuffer.bottom = PointBuffer.y;
			LocationBuffer.left = LocationBuffer.right = PointBuffer.x;

			NewBead->SetDimensionalScaleFactor(DIMENSIONAL_X_FACTOR, ScaleFactors(DIMENSIONAL_X_FACTOR));
			NewBead->SetDimensionalScaleFactor(DIMENSIONAL_Y_FACTOR, ScaleFactors(DIMENSIONAL_Y_FACTOR));

			NewBead->SetBeadLocation(LocationBuffer);

			MainRosary.AddExistingRosaryBead(NewBead);
		}
	}

	//now create the downward chain. As it turns out the bezier curve ends right where we want it to, so just go straight downward
	BeadManager RosaryChain;

	for (int DrawLoop = 0; DrawLoop < 5; ++DrawLoop) {
		switch (DrawLoop) {
			case 0: //Our father bead
			case 4:
				PointBuffer.y += int(25.0 * ScaleFactors(DIMENSIONAL_Y_FACTOR));
				NewBead = new OurFatherBead(this->RosaryPrayers);
				break;
			case 1: //Special Hail Mary bead
				PointBuffer.y += int(25.0 * ScaleFactors(DIMENSIONAL_Y_FACTOR));
				NewBead = new HailMaryBead(this->RosaryPrayers);
				break;
			case 2: //Hail Mary bead
			case 3:
				PointBuffer.y += int(20.0 * ScaleFactors(DIMENSIONAL_Y_FACTOR));
				NewBead = new HailMaryBead(this->RosaryPrayers); 
				break;
			default:
				//Weird memory error, should never-ever happen!!!
				MessageBox(NULL, "Unknown Memory Error!", "Memory Corruption!", MB_OK | MB_ICONEXCLAMATION);
				break;
		}
		if (NewBead == 0) {
			continue;
		}
		LocationBuffer.top = LocationBuffer.bottom = PointBuffer.y;
		LocationBuffer.left = LocationBuffer.right = PointBuffer.x;

		NewBead->SetDimensionalScaleFactor(DIMENSIONAL_X_FACTOR, ScaleFactors(DIMENSIONAL_X_FACTOR));
		NewBead->SetDimensionalScaleFactor(DIMENSIONAL_Y_FACTOR, ScaleFactors(DIMENSIONAL_Y_FACTOR));

		NewBead->SetBeadLocation(LocationBuffer);

		RosaryChain.AddExistingRosaryBead(NewBead);
	}

	//now because we created the rosary graphically, we have to reverse it for the progression to make any sense
	BeadManager RosaryChainReverse;

	//finally add the cross bead
	NewBead = new TheCross(0);
	NewBead->SetBeadLocation(CRect(int(PointBuffer.x - 35.0 * ScaleFactors(DIMENSIONAL_X_FACTOR)), int(PointBuffer.y + 20.0 * ScaleFactors(DIMENSIONAL_Y_FACTOR)), int(PointBuffer.x + 35.0 * ScaleFactors(DIMENSIONAL_X_FACTOR)), int(PointBuffer.y + 120.0 * ScaleFactors(DIMENSIONAL_Y_FACTOR))));
	RosaryChainReverse.AddExistingRosaryBead(NewBead);

	BeadPtr CurrentBead = RosaryChain.ResetBeadItrEnd();
	while (CurrentBead != NULL) {
		RosaryChainReverse.AddExistingRosaryBead(CurrentBead);
		CurrentBead = RosaryChain.PreviousBead();
	}

	//now assemble the pieces into the main manager
	this->RosaryBeads.AppendManager(&RosaryChainReverse);
	this->RosaryBeads.AppendManager(&MainRosary);
}

void PhysicalRosary::ClearRosaryBeads() {
	this->RosaryBeads.EraseEverything(true);
}

void PhysicalRosary::DrawPhysicalRosary(HDC DrawDC, CRect& LocationSpec) {
	//now create and select the bitmaps

	if (!this->FirstDraw) {
		this->LastDrawLocation = LocationSpec;
		this->FirstDraw = false;
		this->PopulateRosaryBeads(LocationSpec);
	}
	else if (LastDrawLocation != LocationSpec) {
		//The location we're drawing to has changed, this means 
		this->LastDrawLocation = LocationSpec;
		this->PopulateRosaryBeads(LocationSpec);
	}

	HGDIOBJ OldPen = ::SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetYellowPen());

	//draw all the beads
	int Counter = 0, CenterX, CenterY;
	CRect BeadLocationBuffer;

	BeadPtr BeadLoop = RosaryBeads.ResetBeadItrBegin();
	while (nullptr != BeadLoop) {
		BeadLocationBuffer = BeadLoop->GetBeadLocation();

		CenterX = (BeadLocationBuffer.left + BeadLocationBuffer.right) / 2;
		CenterY = (BeadLocationBuffer.top + BeadLocationBuffer.bottom) / 2;
		
		if (Counter == 0) {
			//move to where we need to be, LineTo doesn't work unless we have a previous point to go from
			::MoveToEx(DrawDC, CenterX, CenterY, NULL);
		}
		else {
			//draw the line
			::LineTo(DrawDC, CenterX, CenterY);
		}
	
		BeadLoop = RosaryBeads.NextBead();
		Counter++;
	}

	BeadLoop = RosaryBeads.ResetBeadItrBegin();
	while (nullptr != BeadLoop) {
		BeadLoop->DrawBead(DrawDC);
		BeadLoop = RosaryBeads.NextBead();
	}

	SelectObject(DrawDC, (HGDIOBJ)OldPen);
}