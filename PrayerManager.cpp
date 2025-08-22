#include "StdAfx.h"
#include "PrayerManager.h"
#include "resource.h"

const int PrayerManager::PrayerStrings[MAX_PRAYERS] = {IDS_APOSTLE, IDS_OURFATHER, IDS_HAILMARY, IDS_GLORYBE, IDS_HOLYQUEEN, IDS_MICHAEL, IDS_MEMORARE, IDS_FATIMA};
const int PrayerManager::PrayerNameStrings[MAX_PRAYERS] = {IDS_APOSTLE_NAME, IDS_OURFATHER_NAME, IDS_HAILMARY_NAME, IDS_GLORYBE_NAME, IDS_HOLYQUEEN_NAME, IDS_MICHAEL_NAME, IDS_MEMORARE_NAME, IDS_FATIMA_NAME};

PrayerManager::PrayerManager(void)
{
}

PrayerManager::~PrayerManager(void)
{
	ClearAllPrayers();
}

const Prayer* PrayerManager::GetPrayerBasedOnType(PrayerTypes TargetType) {
	size_t LookupIndex = static_cast<size_t>(TargetType);
	if (this->PrayerStorage.size() < LookupIndex) {
		return this->PrayerStorage[LookupIndex];
	}
	return NULL;
}

void PrayerManager::LoadAllPrayers(PrayerManager& DestinationManager) {
	DestinationManager.ClearAllPrayers();

	for (unsigned short PrayerLoop = 0; PrayerLoop < MAX_PRAYERS; ++PrayerLoop) {

		Prayer* PrayerBuffer = new Prayer();

		if (PrayerBuffer != NULL) {
			PrayerBuffer->SetPrayerType((PrayerTypes)PrayerLoop);
			PrayerBuffer->SetPrayerString(PrayerManager::GetPrayerString(PrayerBuffer->GetPrayerType()));
			PrayerBuffer->SetPrayerNameString(PrayerManager::GetPrayerNameString(PrayerBuffer->GetPrayerType()));
		}
		else {
			//Memory allocation failure... This is really bad!
			MessageBox(NULL, "Unknown Memory Error!", "Error", MB_OK | MB_ICONEXCLAMATION);
			break;
		}

		DestinationManager.PrayerStorage.push_back(PrayerBuffer);
	}
}

void PrayerManager::ClearAllPrayers() {
	for (PrayerCollectionCItr DeleteLoop = this->PrayerStorage.begin(); DeleteLoop != this->PrayerStorage.end(); ++DeleteLoop) {
		delete *DeleteLoop;
	}
	this->PrayerStorage.clear();
}

CString PrayerManager::GetPrayerString(PrayerTypes TargetPrayer) 
{
	CString StringStorage;
	StringStorage.LoadString(PrayerManager::PrayerStrings[(unsigned short)TargetPrayer]);
	return StringStorage;
}

CString PrayerManager::GetPrayerNameString(PrayerTypes TargetPrayer) 
{
	CString StringStorage;
	StringStorage.LoadString(PrayerManager::PrayerNameStrings[(unsigned short)TargetPrayer]);
	return StringStorage;
}