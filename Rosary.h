// Rosary.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols



//Functions from the DLLs that this application needs

//*************** Functions from DwmAPI.dll ******************************

typedef HRESULT (WINAPI* DwmExtendFrameIntoClientAreaFunction)(HWND, const MARGINS*);
typedef HRESULT (WINAPI* DwmEnableBlurBehindWindowFunction)(HWND, const DWM_BLURBEHIND*);
typedef HRESULT (WINAPI* DwmIsCompositionEnabledFunction)(BOOL*);

//*************** Functions from UxTheme.dll *****************************

typedef HRESULT (WINAPI* BufferedPaintInitOrUnInitFunction)(VOID); //For both BufferedPaintInit and BufferedPaintUnInit (same prototype)
typedef HPAINTBUFFER (WINAPI* BeginBufferedPaintFunction)(HDC, const RECT*, BP_BUFFERFORMAT, BP_PAINTPARAMS*, HDC*);
typedef HRESULT (WINAPI* EndBufferedPaintFunction)(HPAINTBUFFER, BOOL);
typedef HRESULT (WINAPI* BufferedPaintSetAlphaFunction)(HPAINTBUFFER, const RECT*, BYTE);
typedef HRESULT (WINAPI* DrawThemeTextExFunction)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, LPRECT, const DTTOPTS*);

//NOTE: Other functions used in this program are OpenThemeData and CloseThemeData.


// CRosaryApp:
// See Rosary.cpp for the implementation of this class
//

class CRosaryApp : public CWinApp
{
public:
	CRosaryApp();
	virtual ~CRosaryApp();


// Overrides
	public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()

//Custom variables

public:
	bool IsDWMPossible() const;

	static const DwmEnableBlurBehindWindowFunction EnableBlurFunction();
	static const DwmIsCompositionEnabledFunction CompositionEnabledFunction();
	static const DwmExtendFrameIntoClientAreaFunction ExtendFrameFunction();

	static const BufferedPaintInitOrUnInitFunction BufferedPaintInitialize();
	static const BufferedPaintInitOrUnInitFunction BufferedPaintUnInitialize();
	static const BeginBufferedPaintFunction BufferedPaintBegin();
	static const EndBufferedPaintFunction BufferedPaintEnd();
	static const BufferedPaintSetAlphaFunction SetBufferedPaintAlpha();
	static const DrawThemeTextExFunction DrawThemedText();

private:
	static HMODULE DwmAPIDllHandle;
	static HMODULE UxThemeDllHandle;

	static void CheckDwmAPIHandleStatus();
	static void CheckUxThemeDllHandleStatus();
};

extern CRosaryApp theApp;