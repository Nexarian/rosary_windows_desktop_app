#include "StdAfx.h"
#include "Prayer.h"
#include "RosaryBead.h"

Prayer::Prayer(void)
{
}

Prayer::~Prayer(void)
{
}

RosaryPicture* Prayer::SetAttachedRosaryPicture() const {
	return this->AttachedPicture;
}
void Prayer::SetAttachedRosaryPicture(RosaryPicture* NewPicture) {
	this->AttachedPicture = NewPicture;
}

CString Prayer::GetPrayerString() const {
	return this->PrayerString;
}
void Prayer::SetPrayerString(const CString& NewString) {
	this->PrayerString = NewString;
}

CString Prayer::GetPrayerNameString() const {
	return this->PrayerNameString;
}
void Prayer::SetPrayerNameString(const CString& NewString) {
	this->PrayerNameString = NewString;
}

PrayerTypes Prayer::GetPrayerType() const {
	return this->CurrentType;
}
void Prayer::SetPrayerType(PrayerTypes NewType) {
	this->CurrentType = NewType;
}