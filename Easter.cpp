#include "StdAfx.h"
#include "easter.h"

Easter::Easter(void)
{
}

Easter::~Easter(void)
{
}


/*           Simple EASTER date programme                    *
 *           ============================                    *
 * Read the year from the command line (no error checking!)  *
 * and write the date of Easter, according to the Gregorian  *
 * calendar (for years after 1752) or the Julian Calendar    *
 * (for years before 1753), to standard output               *
 * Simon Kershaw: 29.Jan, 1996, 2.Feb.1996.                  *
 */

/*
 *   Copyright (c) Simon Kershaw 1996. All rights reserved.  *
 *   ================================= ====================  *
 *     This code may be reproduced and used, without fee,    *
 *     in part or in full provided the copyright notice and  *
 *     these conditions are distributed with it.  No fee,    *
 *     other than recovery of reasonable costs, may be       *
 *     charged without explicit permission from the          *
 *     author, Simon Kershaw, <webmaster@ely.anglican.org>.  *
 *     All rights reserved.                                  *
 */

/*
 * The date of Easter Day was defined by the Council of      *
 * Nicaea in AD325 as the Sunday after the first full moon   *
 * which falls on or after the Spring Equinox.  The          *
 * Equinox is assumed to always fall on 21st March, so the   *
 * calculation reduces to determining the date of the full   *
 * moon and the date of the following Sunday.  The algorithm *
 * used here was introduced around the year 532 by Dionysius *
 * Exiguus.  Under the Julian Calendar a simple 19-year      *
 * cycle is used to track the phases of the Moon.  Under the *
 * Gregorian Calendar (devised by Clavius and Lilius, and    *
 * introduced by Pope Gregory XIII in October 1582, and into *
 * Britain and its then colonies in September 1752) two      *
 * correction factors are added to make the cycle more       *
 * accurate.                                                 *
 */
SYSTEMTIME Easter::GetEaster(int Year)
{
	SYSTEMTIME ReturnTime;
    int PaschalFM, DominicalNum, Temp, Easter;

	PaschalFullMoon(Year, PaschalFM, DominicalNum);

    Temp = (4 - PaschalFM - DominicalNum) % 7;
    if (Temp < 0) Temp += 7;

    /* Easter as the number of days after 21st March */
    Easter = PaschalFM + Temp + 1;

	ZeroMemory(&ReturnTime, sizeof(ReturnTime)); //clear the return buffer

	ReturnTime.wYear = Year; //Always the year we want
	ReturnTime.wDayOfWeek = 0; //Always on Sunday

	if (Easter < 11) { //A day in March
		ReturnTime.wDay = Easter + 21;
		ReturnTime.wMonth = 3; //March
	}
	else {
		ReturnTime.wDay = Easter - 10;
		ReturnTime.wMonth = 4; //April
	}

	return ReturnTime;
}

void Easter::PaschalFullMoon(int Year, int &Paschal, int &Dominical) {
	 /* the Golden number */
	int Golden = (Year % 19) + 1;

    if (Year <= 1752) {
		/* JULIAN CALENDAR */
		/* the "Dominical number" - finding a Sunday */
		Dominical = (Year + (Year / 4) + 5) % 7;
		if (Dominical < 0) Dominical += 7;

		/* uncorrected date of the Paschal full moon */
		Paschal = (3 - (11 * Golden) - 7) % 30;
		if (Paschal < 0) Paschal += 30;
    }
    else
    {
		/* GREGORIAN CALENDAR */
		/* the "Dominical number" - finding a Sunday */
		Dominical = (Year + (Year / 4) - (Year / 100) + (Year / 400)) % 7;
		if (Dominical < 0) Dominical += 7;

		/* the solar and lunar corrections */
		int Solar = (Year-1600) / 100 - (Year - 1600)/400;
		int Lunar = (((Year - 1400) / 100) * 8) / 25;

		/* uncorrected date of the Paschal full moon */
		Paschal = (3 - (11 * Golden) + Solar - Lunar) % 30;
		if (Paschal < 0) Paschal += 30;
    }

	 /* corrected date of the Paschal full moon - days after 21st March */
    if ((Paschal == 29) || (Paschal == 28 && Golden > 11))
      --Paschal;
}