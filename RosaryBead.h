#pragma once

#include <cmath>
#include <Graphics.h>
#include <MultiArray.h>
#include "PrayerManager.h"
#include "RosaryPictureManager.h"

using namespace std;

enum BeadType {
	DecadeDelimiter,
	MainDecade,
	Cross,
	CenterPiece,
	Placeholder,
	NoType
};

enum DimensionalFactor {
	DIMENSIONAL_X_FACTOR = 0,  //index of the x factor
	DIMENSIONAL_Y_FACTOR = 1,  //index of the y factor
	DIMENSIONAL_MAX_FACTOR = 2 //total number of factors
};

enum MovementType {
	NEXT_BEAD = 0,
	PREVIOUS_BEAD = 1,
	NO_MOVEMENT = 2,
	INVALID_REQUEST = 3
};

enum StartLocation {
	Forwards = 0,
	Backwards = 1
};

struct PrayerMovement {
	MovementType Movement;
	Prayer* DestinationPrayer;
};

class RosaryBead
{
public:
	RosaryBead(PrayerManager* NewManager);
	virtual ~RosaryBead(void);

	CRect GetBeadLocation() const;
	virtual void SetBeadLocation(const CRect& NewLocation);

	bool GetBeadSelected() const;
	void SetBeadSelected(bool NewSelected);

	double GetDimensionalScaleFactor(DimensionalFactor DestDim);
	void SetDimensionalScaleFactor(DimensionalFactor DestDim, double ScaleFactor);

	unsigned long GetBeadIndex() const;
	void SetBeadIndex(unsigned long NewIndex);

	bool GetBeadHighlight() const;
	void SetBeadHighlight(bool NewHighlight);

	PrayerManager* GetPrayerManager() const;
	void SetPrayerManager(PrayerManager* NewManager);

	//virtual void StartPraying();
	//virtual PrayerMovement GetNextPrayer();
	//virtual PrayerMovement GetPreviousPrayer();

	virtual BeadType GetBeadType() const;
	virtual void DrawBead(HDC DrawDC);
	virtual bool DetectIntersect(const CPoint& CandidatePoint) const;

	virtual RosaryBead& operator=(const RosaryBead& CopyBead);
	virtual bool operator==(const RosaryBead& CompareBead);
	virtual bool operator!=(const RosaryBead& CompareBead);

protected:
	CRect BeadLocation;
	bool Selected, Highlighted;
	MultiArray<double> DimensionalScaleFactors;
	unsigned long BeadIndex;
	PrayerManager* LocalPrayerManager;
	//MultiStateDescriptor* BeadStates;
};