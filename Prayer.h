#pragma once

#include "RosaryPicture.h"

enum PrayerTypes {
	ApostlesCreed = 0,
	OurFather = 1,
	HailMary = 2,
	GloryBe = 3,
	HolyQueen = 4,
	Michael = 5,
	Memorare = 6,
	Fatima = 7
};

#define MAX_PRAYERS 8


class Prayer
{
public:
	Prayer(void);
	virtual ~Prayer(void);

	RosaryPicture* SetAttachedRosaryPicture() const;
	void SetAttachedRosaryPicture(RosaryPicture* NewPicture);

	CString GetPrayerString() const;
	void SetPrayerString(const CString& NewString);

	CString GetPrayerNameString() const;
	void SetPrayerNameString(const CString& NewString);

	PrayerTypes GetPrayerType() const;
	void SetPrayerType(PrayerTypes NewType);

private:
	CString PrayerString;
	CString PrayerNameString;

	RosaryPicture* AttachedPicture;
	PrayerTypes CurrentType;
};
