// Rosary.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "Rosary.h"
#include "RosaryDlg.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CRosaryApp

BEGIN_MESSAGE_MAP(CRosaryApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

// CRosaryApp construction

HMODULE CRosaryApp::DwmAPIDllHandle;
HMODULE CRosaryApp::UxThemeDllHandle;

CRosaryApp::CRosaryApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	//Attempt to load the two dlls that this program needs dynamically
}

CRosaryApp::~CRosaryApp() {
	if (nullptr != this->DwmAPIDllHandle) {
		::FreeLibrary(this->DwmAPIDllHandle);
	}
	if (nullptr != this->UxThemeDllHandle) {
		::FreeLibrary(this->UxThemeDllHandle);
	}
}

// The one and only CRosaryApp object

CRosaryApp theApp;


// CRosaryApp initialization

BOOL CRosaryApp::InitInstance()
{
	// InitCommonControls() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	//InitCommonControls();

	INITCOMMONCONTROLSEX ControlClasses;
	ZeroMemory(&ControlClasses, sizeof(INITCOMMONCONTROLSEX));

	ControlClasses.dwSize = sizeof(INITCOMMONCONTROLSEX);
	ControlClasses.dwICC = ICC_STANDARD_CLASSES | ICC_DATE_CLASSES;

	ASSERT(InitCommonControlsEx(&ControlClasses) == TRUE);

	CWinApp::InitInstance();
	
	CRosaryDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}

bool CRosaryApp::IsDWMPossible() const {
	CRosaryApp::CheckDwmAPIHandleStatus();
	return this->DwmAPIDllHandle != NULL;
}

void CRosaryApp::CheckDwmAPIHandleStatus() {
	if (CRosaryApp::DwmAPIDllHandle == NULL) {
		CRosaryApp::DwmAPIDllHandle = ::LoadLibraryW(L"dwmapi.dll");
	}
}
void CRosaryApp::CheckUxThemeDllHandleStatus() {
	if (CRosaryApp::UxThemeDllHandle == NULL) {
		CRosaryApp::UxThemeDllHandle = ::LoadLibraryW(L"uxtheme.dll");
	}
}

const DwmEnableBlurBehindWindowFunction CRosaryApp::EnableBlurFunction() {
	static DwmEnableBlurBehindWindowFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckDwmAPIHandleStatus();
		FunctionBuffer = (DwmEnableBlurBehindWindowFunction)GetProcAddress(CRosaryApp::DwmAPIDllHandle, "DwmEnableBlurBehindWindow");
	}
	return FunctionBuffer;
}
const DwmIsCompositionEnabledFunction CRosaryApp::CompositionEnabledFunction() {
	static DwmIsCompositionEnabledFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckDwmAPIHandleStatus();
		FunctionBuffer = (DwmIsCompositionEnabledFunction)GetProcAddress(CRosaryApp::DwmAPIDllHandle, "DwmIsCompositionEnabled");
	}
	return FunctionBuffer;
}
const DwmExtendFrameIntoClientAreaFunction CRosaryApp::ExtendFrameFunction() {
	static DwmExtendFrameIntoClientAreaFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckDwmAPIHandleStatus();
		FunctionBuffer = (DwmExtendFrameIntoClientAreaFunction)GetProcAddress(CRosaryApp::DwmAPIDllHandle, "DwmExtendFrameIntoClientArea");
	}
	return FunctionBuffer;
}
const BufferedPaintInitOrUnInitFunction CRosaryApp::BufferedPaintInitialize() {
	static BufferedPaintInitOrUnInitFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (BufferedPaintInitOrUnInitFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "BufferedPaintInit");
	}
	return FunctionBuffer;
}
const BufferedPaintInitOrUnInitFunction CRosaryApp::BufferedPaintUnInitialize() {
	static BufferedPaintInitOrUnInitFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (BufferedPaintInitOrUnInitFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "BufferedPaintUnInit");
	}
	return FunctionBuffer;
}
const BeginBufferedPaintFunction CRosaryApp::BufferedPaintBegin() {
	static BeginBufferedPaintFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (BeginBufferedPaintFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "BeginBufferedPaint");
	}
	return FunctionBuffer;
}
const EndBufferedPaintFunction CRosaryApp::BufferedPaintEnd() {
	static EndBufferedPaintFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (EndBufferedPaintFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "EndBufferedPaint");
	}
	return FunctionBuffer;
}
const BufferedPaintSetAlphaFunction CRosaryApp::SetBufferedPaintAlpha() {
	static BufferedPaintSetAlphaFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (BufferedPaintSetAlphaFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "BufferedPaintSetAlpha");
	}
	return FunctionBuffer;
}
const DrawThemeTextExFunction CRosaryApp::DrawThemedText() {
	DrawThemeTextExFunction FunctionBuffer = NULL;
	if (FunctionBuffer == NULL) {
		CRosaryApp::CheckUxThemeDllHandleStatus();
		FunctionBuffer = (DrawThemeTextExFunction)GetProcAddress(CRosaryApp::UxThemeDllHandle, "DrawThemeTextEx");
	}
	return FunctionBuffer;
}