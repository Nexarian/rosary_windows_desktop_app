#pragma once

#include "Prayer.h"
#include <vector>


typedef std::vector<Prayer*> PrayerCollection;
typedef PrayerCollection::iterator PrayerCollectionItr;
typedef PrayerCollection::const_iterator PrayerCollectionCItr;

class PrayerManager
{
public:
	PrayerManager(void);
	virtual ~PrayerManager(void);

	const Prayer* GetPrayerBasedOnType(PrayerTypes TargetType);

	void LoadAllPrayers();

	static void LoadAllPrayers(PrayerManager& DestinationManager);

private:

	void ClearAllPrayers();

	const static int PrayerStrings[MAX_PRAYERS];
	const static int PrayerNameStrings[MAX_PRAYERS];

	static CString GetPrayerString(PrayerTypes TargetPrayer);
	static CString GetPrayerNameString(PrayerTypes TargetPrayer);

	std::vector<Prayer*> PrayerStorage;
};
