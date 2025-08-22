// RosaryDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Rosary.h"
#include "RosaryDlg.h"
#include "Easter.h"
#include "PhysicalRosary.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()


// CRosaryDlg dialog



CRosaryDlg::CRosaryDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRosaryDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	this->RosaryPosition = -1;
	this->m_Calendar = 0;
}

CRosaryDlg::~CRosaryDlg() {
	//close the theme
	HRESULT hRet = S_FALSE;
	if (nullptr != m_hTheme) { 
		hRet = ::CloseThemeData(m_hTheme);
		if(SUCCEEDED(hRet)) {
			m_hTheme = NULL;
		}
	}
}

void CRosaryDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_EASTER, m_Easter);
	DDX_Control(pDX, IDC_PRAYER, m_Prayer);
	DDX_Control(pDX, IDC_FIRSTADVENT, m_Advent);
	DDX_Control(pDX, IDC_ASHWEDNESDAY, m_AshWednesday);
	DDX_Control(pDX, IDC_CHRISTMAS, m_Christmas);
	DDX_Control(pDX, IDC_ASCENSION, m_Ascension);
	DDX_Control(pDX, IDC_PENTECOST, m_Pentecost);
	DDX_Control(pDX, IDC_MYSTERY0, m_Mystery);
	DDX_Control(pDX, IDC_MYSTERY1, m_Mystery1);
	DDX_Control(pDX, IDC_MYSTERY2, m_Mystery2);
	DDX_Control(pDX, IDC_MYSTERY3, m_Mystery3);
	DDX_Control(pDX, IDC_MYSTERY4, m_Mystery4);
	DDX_Control(pDX, IDC_MYSTERY5, m_Mystery5);

	//The following are removed because we owner-draw these due to incompatibilities with aero
	//DDX_Control(pDX, IDC_PREVIOUS, m_PreviousButton);
	//DDX_Control(pDX, IDC_NEXT, m_NextButton);
	//DDX_Control(pDX, IDC_MONTHCALENDAR, m_Calendar);
	//DDX_Control(pDX, IDC_PREVIOUS2, m_PreviousDecadeButton);
	//DDX_Control(pDX, IDC_NEXT2, m_NextDecadeButton);
}

BEGIN_MESSAGE_MAP(CRosaryDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_NOTIFY(DTN_DATETIMECHANGE, IDC_MONTHCALENDAR, OnMcnSelchangeMonthcalendar)
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR()
	ON_WM_MOUSEMOVE()
	ON_WM_ERASEBKGND()
	ON_WM_DRAWITEM()
	ON_WM_DWMCOMPOSITIONCHANGED()
	ON_BN_CLICKED(IDC_NEXT, &CRosaryDlg::OnBnClickedNext)
	ON_BN_CLICKED(IDC_PREVIOUS, &CRosaryDlg::OnBnClickedPrevious)
	ON_BN_CLICKED(IDC_PREVIOUS2, &CRosaryDlg::OnBnClickedPrevious2)
	ON_BN_CLICKED(IDC_NEXT2, &CRosaryDlg::OnBnClickedNext2)
END_MESSAGE_MAP()


// CRosaryDlg message handlers

BOOL CRosaryDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (nullptr != pSysMenu) {
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty()) {
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	StdFont BF(18, false, false, false, "ItalicT", FAMILY_SCRIPT, WEIGHT_BOLD);
	StaticBrush.CreateSolidBrush(RGB(0, 0, 255));

	LOGFONT FProperties = BF.GetFontProperties();
	StaticFont.CreateFontIndirect(&FProperties);

	m_Prayer.SetFont(&StaticFont);
	m_Prayer.ModifyStyle ( SS_TYPEMASK, SS_OWNERDRAW );

	BF.CreateNewFont(21, false, false, false, "Times New Roman", FAMILY_ROMAN, WEIGHT_NORMAL);
	FProperties = BF.GetFontProperties();
	DateFont.CreateFontIndirect(&FProperties);

	m_Easter.SetFont(&DateFont);
	m_Advent.SetFont(&DateFont);
	m_AshWednesday.SetFont(&DateFont);
	m_Mystery.SetFont(&DateFont);
	m_Christmas.SetFont(&DateFont);
	m_Ascension.SetFont(&DateFont);
	m_Pentecost.SetFont(&DateFont);

	RosaryPictureManager::LoadAllPictures(this->RosaryPictures);
	PrayerManager::LoadAllPrayers(this->RosaryPrayerManager);

	this->RosaryDraw.SetRosaryPrayers(&this->RosaryPrayerManager);

	OnCompositionChanged();

	OnMcnSelchangeMonthcalendar(0, 0);

	m_hTheme = ::OpenThemeData(m_hWnd, L"globals");

	return TRUE;  // return TRUE  unless you set the focus to a control
}

HBRUSH CRosaryDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	//Now we can change the color of the static text
	HBRUSH BrushBuffer = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	switch (nCtlColor) {
		case CTLCOLOR_STATIC:
			pDC->SetTextColor(RGB(255, 255, 0));
			pDC->SetBkColor(RGB(0, 0, 100));
			pDC->SetBkMode(OPAQUE);
			BrushBuffer = (HBRUSH)StaticBrush.m_hObject;
			break;
	}

	return BrushBuffer;
}

void CRosaryDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

BOOL CRosaryDlg::OnEraseBkgnd(CDC* pDC) 
{
	return FALSE;
}

void CRosaryDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct) {
	//all static controls in this program are owner-drawn
	if (lpDrawItemStruct->CtlType == ODT_STATIC) {
		BITMAPINFO bmi = {0};        // bitmap header 

		//get the CStatic control that we're dealing with
		CWnd* ControlItem = GetDlgItem(lpDrawItemStruct->CtlID);
		CStatic* ControlBuffer = static_cast<CStatic*>(ControlItem);

		//now get the location of the control
		CRect rcCtrl;
		ControlBuffer->GetClientRect(&rcCtrl);

		VOID *pvBits;          // pointer to DIB section 

		// setup bitmap info  
		// set the bitmap width and height to 60% of the width and height of each of the three horizontal areas. Later on, the blending will occur in the center of each of the three areas. 
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = rcCtrl.Width();
		bmi.bmiHeader.biHeight = -rcCtrl.Height(); // negative because DrawThemeTextEx() uses a top-down DIB
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 32;         // four 8-bit components 
		bmi.bmiHeader.biCompression = BI_RGB;

		DTTOPTS dto = { sizeof(DTTOPTS) };
        dto.dwFlags = DTT_COMPOSITED | DTT_GLOWSIZE | DTT_TEXTCOLOR;
		dto.crText = RGB(0, 0, 0);
		dto.iGlowSize = 15;

		//determine the color of current the mystery label
		COLORREF SelectedTextColor = RGB(255, 0, 255);
		switch (RosaryDecade) {
			case 0:
				if (lpDrawItemStruct->CtlID == IDC_MYSTERY1) dto.crText = SelectedTextColor;
				break;
			case 1:
				if (lpDrawItemStruct->CtlID == IDC_MYSTERY2) dto.crText = SelectedTextColor;
				break;
			case 2:
				if (lpDrawItemStruct->CtlID == IDC_MYSTERY3) dto.crText = SelectedTextColor;
				break;
			case 3:
				if (lpDrawItemStruct->CtlID == IDC_MYSTERY4) dto.crText = SelectedTextColor;
				break;
			case 4:
				if (lpDrawItemStruct->CtlID == IDC_MYSTERY5) dto.crText = SelectedTextColor;
				break;
		}

		// create our DIB section and select the bitmap into the dc 
		
		//create the memory DC
		HDC DrawDC = ::CreateCompatibleDC(lpDrawItemStruct->hDC);

		HBITMAP DrawBitmap = CreateDIBSection(DrawDC, &bmi, DIB_RGB_COLORS, &pvBits, NULL, 0x0);
		HBITMAP OldBitmap = (HBITMAP)SelectObject(DrawDC, (HGDIOBJ)DrawBitmap);
		HFONT OldFont = (HFONT)SelectObject(DrawDC, this->DateFont.m_hObject);

		CString LabelText;
		ControlBuffer->GetWindowText(LabelText);

		int LengthBuffer = LabelText.GetLength() * 2;
		wchar_t* Buffer = new wchar_t[LengthBuffer + 1];
		Buffer[LengthBuffer] = L'\0';
		mbstowcs(Buffer, LabelText, LengthBuffer);

		CRosaryApp::DrawThemedText()(m_hTheme, DrawDC, 0, 0, Buffer, -1, DT_CENTER|DT_NOPREFIX|DT_WORDBREAK, rcCtrl, &dto);

		BitBlt(lpDrawItemStruct->hDC, rcCtrl.left, rcCtrl.top, rcCtrl.Width(), rcCtrl.Height()+100, DrawDC, 0, 0, SRCCOPY);

		SelectObject(DrawDC, (HGDIOBJ)OldBitmap);
		DeleteObject((HGDIOBJ)DrawBitmap);
		DeleteDC(DrawDC);

		delete [] Buffer;
	}
	//Currently this program doesn't owner-draw any other control
}

//  If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CRosaryDlg::OnPaint() 
{
	if (IsIconic())	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else {
		CRect WindowRect;
		GetClientRect(&WindowRect);

		//get the DC of the window
		HDC WindowDC = ::GetDC(m_hWnd);

		//create the memory DC
		HDC DrawDC = ::CreateCompatibleDC(WindowDC);

		//now create and select the bitmaps

		BITMAPINFO bmi = {0};        // bitmap header 
		VOID *pvBits;          // pointer to DIB section 

		// setup bitmap info  
		// set the bitmap width and height to 60% of the width and height of each of the three horizontal areas. Later on, the blending will occur in the center of each of the three areas. 
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = WindowRect.Width();
		bmi.bmiHeader.biHeight = WindowRect.Height();
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 32;         // four 8-bit components 
		bmi.bmiHeader.biCompression = BI_RGB;
		bmi.bmiHeader.biSizeImage = bmi.bmiHeader.biWidth * bmi.bmiHeader.biHeight * 4;

		// create our DIB section and select the bitmap into the dc 
		HBITMAP DrawBitmap = CreateDIBSection(DrawDC, &bmi, DIB_RGB_COLORS, &pvBits, NULL, 0x0);
		HBITMAP OldBitmap = (HBITMAP)SelectObject(DrawDC, (HGDIOBJ)DrawBitmap);

		//Draw a blue rectangle for the background
		
		HBRUSH OldBrush = (HBRUSH)SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetBlueBrush());
		HPEN OldPen = (HPEN)SelectObject(DrawDC, (HGDIOBJ)CommonGDIGraphics::GetBluePen());
		Rectangle(DrawDC, WindowRect.left, WindowRect.top, WindowRect.right, WindowRect.bottom);
		SelectObject(DrawDC, (HGDIOBJ)OldBrush);
		SelectObject(DrawDC, (HGDIOBJ)OldPen);

		RosaryPictures.DrawRosaryPictures(DrawDC);

		RosaryDraw.DrawPhysicalRosary(DrawDC, CRect(250, -150, 1500, 550));

		//due to a strange bug in the Windows GDI, values of pure red are totally transparent (don't know why)... To
		//fix this, set it to RGB(254, 0, 0) and nobody will know the difference, however, we need to match on the exact
		//ARGB hexadecimal values. Unfortunately this creates a lot of overhead as we're looping through the whole image twice,
		//but it's what we need to do if we want AERO to work properly. We don't need to do this post-processing step if aero isn't
		//enabled, however :)
		if (IsCompositionEnabled()) {
			for (int y = 0; y < bmi.bmiHeader.biHeight; ++y) {
				for (int x = 0; x < bmi.bmiHeader.biWidth; ++x) {
					UINT32 ValueBuffer = ((UINT32 *)pvBits)[x + y * bmi.bmiHeader.biWidth];

					if (ValueBuffer == 0x00FF0000) { //if red, make non-transparent almost-red
						((UINT32 *)pvBits)[x + y * bmi.bmiHeader.biWidth] = 0xFFFE0000;
					}
					else if (ValueBuffer != 0xFF0000FF) {
						ValueBuffer = (ValueBuffer & 0x00FFFFFF) | 0xFF000000;
						((UINT32 *)pvBits)[x + y * bmi.bmiHeader.biWidth] = ValueBuffer;
					}
				}
			}
		}

		//now copy everything over
		BitBlt(WindowDC, WindowRect.left, WindowRect.top, WindowRect.Width(), WindowRect.Height(), DrawDC, 0, 0, SRCCOPY);

		//clear out the bitmap object
		SelectObject(DrawDC, (HGDIOBJ)OldBitmap);
		DeleteObject((HGDIOBJ)DrawBitmap);
		DeleteDC(DrawDC);

		::ReleaseDC(m_hWnd,  WindowDC);
	}

	CDialog::OnPaint();
}


// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CRosaryDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

afx_msg void CRosaryDlg::OnMouseMove(UINT nFlags, CPoint point) {
	BeadManager* const RosaryBeads = RosaryDraw.GetRosaryBeads();
	if (nullptr == RosaryBeads) {
		return;
	}
	BeadPtr CurrentBead = RosaryBeads->ResetBeadItrBegin();

	bool SomethingChanged = false, CurrentValue;

	while (nullptr != CurrentBead) {
		CurrentValue = CurrentBead->GetBeadHighlight();
		if (CurrentValue != CurrentBead->DetectIntersect(point)) {
			CurrentBead->SetBeadHighlight(!CurrentValue);

			SelectPrayerBasedOnBead(CurrentBead);

			SomethingChanged = true;
		}
		CurrentBead = RosaryBeads->NextBead();
	}

	if (SomethingChanged) {
		Invalidate(FALSE);
	}
}

void CRosaryDlg::OnLButtonUp(UINT nFlags, CPoint point) {

	CString StringStorage;
	RECT CurrentRect;

	const static int PrayerStrings[] = {IDS_APOSTLE, IDS_OURFATHER, IDS_HAILMARY, IDS_GLORYBE, IDS_HOLYQUEEN, IDS_MICHAEL, IDS_MEMORARE, IDS_FATIMA};

	RosaryPicture* PictureBuffer;
	for (unsigned short PictureLoop = 0; PictureLoop < RosaryPictures.GetTotalPictures(); ++PictureLoop) {
		PictureBuffer = RosaryPictures.GetRosaryPicture(PictureLoop);
		CurrentRect = PictureBuffer->GetBitmapLocation();

		if (PtInRect(&CurrentRect, point) == FALSE) {
			PictureBuffer->SetSelected(false);
			continue;
		}
		CString StringStorage;
		StringStorage.LoadString(PrayerStrings[PictureLoop]);

		m_Prayer.SetWindowText(StringStorage);
		PictureBuffer->SetSelected(true);
	}

	Invalidate(FALSE);
}

bool CRosaryDlg::IsCompositionEnabled() const
{
	//check to see if windows supports composition
	BOOL bPossible = theApp.IsDWMPossible();

	if (bPossible) { //if it does support it, then check to see if it's enabled
		BOOL bEnabled; 

		if (nullptr != CRosaryApp::CompositionEnabledFunction) {
			return SUCCEEDED(CRosaryApp::CompositionEnabledFunction()(&bEnabled)) && bEnabled;
		}
	}
	return false; //anything goes wrong, we return false
}

//This is a pretty expensive procedure, we don't want to call this very often.
//Coincidentally it has a lot of window setup code in it, but since it could potentially
//be dynamically changed, put it in here.
void CRosaryDlg::OnCompositionChanged()
{
	const unsigned int NumberControlIDs = 14;
	const int ControlIDArray[] = {
		IDC_MYSTERY0,
		IDC_MYSTERY1,
		IDC_MYSTERY2,
		IDC_MYSTERY3,
		IDC_MYSTERY4,
		IDC_MYSTERY5,
		IDC_EASTER,
		IDC_FIRSTADVENT,
		IDC_ASHWEDNESDAY,
		IDC_CHRISTMAS,
		IDC_ASCENSION,
		IDC_PENTECOST,
		IDC_PRAYER
	};
	DWORD RemoveStyle, AddStyle;

	//Remove any subclassing that may have gone on previously
	if (nullptr != this->m_PreviousButton.m_hWnd) {
		this->m_PreviousButton.UnsubclassWindow();
	}
	if (nullptr != this->m_PreviousOverride.m_hWnd) {
		this->m_PreviousOverride.UnsubclassWindow();
	}

	if (nullptr != this->m_NextButton.m_hWnd) {
		this->m_NextButton.UnsubclassWindow();
	}
	if (nullptr != this->m_NextOverride.m_hWnd) {
		this->m_NextOverride.UnsubclassWindow();
	}

	if (nullptr != this->m_NextDecadeOverride.m_hWnd) {
		this->m_NextDecadeOverride.UnsubclassWindow();
	}
	if (nullptr != this->m_PreviousDecadeOverride.m_hWnd) {
		this->m_PreviousDecadeOverride.UnsubclassWindow();
	}

	//unsubclassthe calendar controls
	if (nullptr != this->m_CalendarOverride.m_hWnd) {
		this->m_CalendarOverride.UnsubclassWindow();
	}
	if (nullptr != this->m_CalendarControl.m_hWnd) {
		this->m_CalendarControl.UnsubclassWindow();
	}

	if (!m_Calendar) {
		this->m_Calendar = static_cast<CDateTimeCtrl*>(GetDlgItem(IDC_MONTHCALENDAR));
	}

    // If composition is now on, tell DWM what part of our window should be glass.
    if (IsCompositionEnabled()) {

		//Create a layered window with a blue transparent color key, so that the "normal" part of the window is transparent
		//and allows the aero glass to shine through.
		ModifyStyleEx(0, WS_EX_LAYERED);
		SetLayeredWindowAttributes(RGB(0, 0, UCHAR_MAX), 0, LWA_COLORKEY);
		
		//turns on to get a true sheet of glass that you can draw on you have to 
		//call BOTH DwmExtendFrameIntoClientArea as well as DwmEnableBlurBehindWindow
		//DwmExtendFrameIntoClientArea eliminates the "border" effect between the NC and the client aera
		//DwmEnableBlurBehindWindow causes the window to respect the alpha channels of the pixels drawn to it
		//which is critical for custom drawing and glassy text. Also, it extends the Aero effect to the rest of the Window

		if (nullptr != CRosaryApp::ExtendFrameFunction) {
			MARGINS mar = {-1, -1, -1, -1};
			CRosaryApp::ExtendFrameFunction()(m_hWnd, &mar); //DwmExtendFrameIntoClientArea(m_hWnd, &mar);
		}

		if (nullptr != CRosaryApp::EnableBlurFunction) {
			DWM_BLURBEHIND BlurCharacteristics;
			BlurCharacteristics.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
			BlurCharacteristics.fEnable = TRUE;
			BlurCharacteristics.hRgnBlur = NULL;
	
			CRosaryApp::EnableBlurFunction()(m_hWnd, &BlurCharacteristics); //DwmEnableBlurBehindWindow(m_hWnd, &BlurCharacteristics);
		}

		this->m_PreviousOverride.SubclassWindow(GetDlgItem(IDC_PREVIOUS)->m_hWnd);
		this->m_NextOverride.SubclassWindow(GetDlgItem(IDC_NEXT)->m_hWnd);
		this->m_PreviousDecadeOverride.SubclassWindow(GetDlgItem(IDC_PREVIOUS2)->m_hWnd);
		this->m_NextDecadeOverride.SubclassWindow(GetDlgItem(IDC_NEXT2)->m_hWnd);

		if (m_Calendar) {
			this->m_CalendarOverride.SubclassWindow(m_Calendar->m_hWnd);
			//SetWindowTheme(m_Calendar->m_hWnd, L"", L"");
		}

		RemoveStyle = 0;
		AddStyle = SS_OWNERDRAW;
    }
	else {
		ModifyStyleEx(WS_EX_LAYERED, 0);

		this->m_PreviousButton.SubclassWindow(GetDlgItem(IDC_PREVIOUS)->m_hWnd);
		this->m_NextButton.SubclassWindow(GetDlgItem(IDC_NEXT)->m_hWnd);

		if (m_Calendar) {
			this->m_CalendarControl.SubclassWindow(m_Calendar->m_hWnd);
		}

		AddStyle = 0;
		RemoveStyle = SS_OWNERDRAW;
	}

	
	//loop through all the controls and set the styles to correspond to what
	//is necessary depending on whether or not window composition is enabled or not
	CWnd* ControlItem;
	CStatic* ControlBuffer;
	for (unsigned int StyleLoop = 0; StyleLoop < NumberControlIDs; ++StyleLoop) {

		ControlItem = GetDlgItem(ControlIDArray[StyleLoop]);
		if (nullptr != ControlItem) {
			ControlBuffer = static_cast<CStatic*>(ControlItem);

			ControlBuffer->ModifyStyle(RemoveStyle, AddStyle);
		}
	}

	//Invalidate everything, as this procedure makes pretty fundamental
	//changes to the way the window is drawn
	Invalidate(TRUE);
}

void CRosaryDlg::OnBnClickedNext()
{
	this->IncrementDecrementRosaryPosition(true);
}

void CRosaryDlg::OnBnClickedPrevious()
{
	this->IncrementDecrementRosaryPosition(false);
}

void CRosaryDlg::OnBnClickedPrevious2()
{
	this->IncrementDecrementRosaryDecade(false);
}

void CRosaryDlg::OnBnClickedNext2()
{
	this->IncrementDecrementRosaryDecade(true);
}

bool CRosaryDlg::_CoreIncrementDecrement(int Number) {
	if (0 == Number) {
		return false;
	}

	BeadManager* RosaryBeads = RosaryDraw.GetRosaryBeads();
	if (nullptr == RosaryBeads) {
		return false;
	}

	for (int i = 0; i < abs(Number); ++i) {

		bool SuccessfulSelection = false;
		bool Increment = Number > 0;
		long ValueBuffer = 0;
		BeadNodePtr SelectionBuffer = NULL;

		do {
			if (Increment) {
				ValueBuffer = RosaryPosition + 1;
				if (ValueBuffer >= RosaryBeads->GetBeadCount()) { //could use modular arithmetic here, but chose not to so as to guard against invalid input
					ValueBuffer = 0;
				}
			}
			else {
				ValueBuffer = RosaryPosition - 1;
				if (ValueBuffer < 0) { //could use modular arithmetic here, but chose not to so as to guard against invalid input
					ValueBuffer = RosaryBeads->GetBeadCount() - 1;
				}
			}

			SelectionBuffer = RosaryBeads->GetBead(ValueBuffer); 

			if (nullptr != SelectionBuffer) {
				SuccessfulSelection = RosaryBeads->SelectBead(SelectionBuffer->GetInternalBead());
			}
			
			RosaryPosition = ValueBuffer;
		} while (!SuccessfulSelection);

		//now update the UI to reflect the which prayer has now been selected
		this->SelectPrayerBasedOnBead(SelectionBuffer->GetInternalBead());

		//now determine what this value is in terms of the current decade of the rosary
		if (4 < RosaryPosition && RosaryPosition < 61) {
			this->RosaryDecade = floor(fabs((RosaryPosition - 6) / 11.0));
		}
		else {
			this->RosaryDecade = -1;
		}
	}

	return true;
}

bool CRosaryDlg::IncrementDecrementUpdateUI(bool Increment, int Number) {
	if (!this->_CoreIncrementDecrement(Increment ? Number : -Number)) {
		return false;
	}
	
	m_Mystery1.Invalidate(FALSE);
	m_Mystery2.Invalidate(FALSE);
	m_Mystery3.Invalidate(FALSE);
	m_Mystery4.Invalidate(FALSE);
	m_Mystery5.Invalidate(FALSE);
	Invalidate(FALSE);

	return true;
}

void CRosaryDlg::IncrementDecrementRosaryDecade(bool Increment) {
	this->IncrementDecrementUpdateUI(Increment, 11);
}

void CRosaryDlg::IncrementDecrementRosaryPosition(bool Increment) {
	this->IncrementDecrementUpdateUI(Increment, 1);
}

void CRosaryDlg::SelectPrayerBasedOnBead(BeadPtr SelectBead) {
	//figure out which prayer is highlighted

	const static int PrayerStrings[] = {IDS_APOSTLE, IDS_OURFATHER, IDS_HAILMARY, IDS_GLORYBE, IDS_HOLYQUEEN, IDS_MICHAEL, IDS_MEMORARE, IDS_FATIMA};
	//const static int PrayerNameStrings[] = {IDS_APOSTLE_NAME, IDS_OURFATHER_NAME, IDS_HAILMARY_NAME, IDS_GLORYBE_NAME, IDS_HOLYQUEEN_NAME, IDS_MICHAEL, IDS_MEMORARE, IDS_FATIMA_NAME};
	int SelectedPrayerName;
	switch (SelectBead->GetBeadType()) {
		case Cross:
			SelectedPrayerName = IDS_HOLYQUEEN_NAME;
			break;
		case DecadeDelimiter:
			SelectedPrayerName = IDS_OURFATHER_NAME;
			break;
		case MainDecade:
			SelectedPrayerName = IDS_HAILMARY_NAME;
			break;
		default:
			SelectedPrayerName = IDS_GLORYBE_NAME;
			break;
	}
	//find the name of the prayer
	CString MatchString;
	MatchString.LoadString(SelectedPrayerName);

	//figure out what picture to graphically activate
	int SelectionIndex;
	RosaryPicture* PictureBuffer;
	for (unsigned short PictureLoop = 0; PictureLoop < RosaryPictures.GetTotalPictures(); ++PictureLoop) {
		PictureBuffer = RosaryPictures.GetRosaryPicture(PictureLoop);
		if (PictureBuffer) {
			if (PictureBuffer->GetPictureName() == MatchString) {
				PictureBuffer->SetSelected(true);
				SelectionIndex = PictureLoop;
			}
			else {
				PictureBuffer->SetSelected(false);
			}
		}
	}

	CString StringStorage;
	RosaryPictures.GetRosaryPicture(SelectionIndex)->SetSelected(true);
	StringStorage.LoadString(PrayerStrings[SelectionIndex]);
	m_Prayer.SetWindowText(StringStorage);
}


int CRosaryDlg::DayOfWeek(int Year, int Month, int Day)	/* Day (0 = Sunday), Month (1 = January, 12 = December)*/
{
	static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
	Year -= Month < 3;
	return (Year + Year / 4 - Year / 100 + Year / 400 + t[Month - 1] + Day) % 7;
}

void CRosaryDlg::OnMcnSelchangeMonthcalendar(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMSELCHANGE pSelChange = reinterpret_cast<LPNMSELCHANGE>(pNMHDR);
	SYSTEMTIME TimeBuffer;
	ZeroMemory(&TimeBuffer, sizeof(TimeBuffer));

	//now determine significant dates
	
	long long EasterDay, ChristmasDay, EpiphanyDay, AshWedDay, AscensionThurs, Pentecost, Advent1stDay, Today;

	m_Calendar->GetTime(&TimeBuffer);
	Today = SystemTimeToUTC(&TimeBuffer);
	
	Easter FindEaster; //easter is so complex it needs its own class

	TimeBuffer = FindEaster.GetEaster(TimeBuffer.wYear);
	EasterDay = SystemTimeToUTC(&TimeBuffer);

	TimeBuffer.wDay = 25;
	TimeBuffer.wMonth = 12; //December
	ChristmasDay = SystemTimeToUTC(&TimeBuffer);
	Advent1stDay = ChristmasDay - ComputeTimeLength(0, 0, 21 + DayOfWeek(TimeBuffer.wYear, TimeBuffer.wMonth, TimeBuffer.wDay)); //should be a sunday

	TimeBuffer.wDay = 6;
	TimeBuffer.wMonth = 1; //January
	EpiphanyDay = SystemTimeToUTC(&TimeBuffer);

	//UTC is recorded in nanoseconds, so convert 46 days (yes, Lent is 46 days) to nanoseconds and then subtract
	AshWedDay = EasterDay - ComputeTimeLength(0, 0, 46); //hopefully this is a wednesday

	//Ascension Thursday is the 40th day after Easter, meaning it is 39 days
	AscensionThurs = EasterDay + ComputeTimeLength(0, 0, 39);

	//Pentecost is 10 days after Ascension Thursday
	Pentecost = AscensionThurs + ComputeTimeLength(0, 0, 10);

	//now that we've figured out when these things are, tell the user!
	for (int DisplayLoop = 0; DisplayLoop <= 5; ++DisplayLoop) {

		CStatic* ControlBuffer;
		long long DateBuffer;
		CString TextBuffer;

		switch (DisplayLoop) {
			case 0:
				ControlBuffer = &m_Easter;
				DateBuffer = EasterDay;
				TextBuffer = "Easter: ";
				break;
			case 1:
				ControlBuffer = &m_Advent;
				DateBuffer = Advent1stDay;
				TextBuffer = "The First Day of Advent: ";
				break;
			case 2:
				ControlBuffer = &m_AshWednesday;
				DateBuffer = AshWedDay;
				TextBuffer = "Ash Wednesday: ";
				break;
			case 3:
				ControlBuffer = &m_Christmas;
				DateBuffer = ChristmasDay;
				TextBuffer = "Christmas Day: ";
				break;
			case 4:
				ControlBuffer = &m_Ascension;
				DateBuffer = AscensionThurs;
				TextBuffer = "Ascension Thursday: ";
				break;
			case 5:
				ControlBuffer = &m_Pentecost;
				DateBuffer = Pentecost;
				TextBuffer = "Pentecost: ";
				break;
		}

		TimeBuffer = UTCToSystemTime(DateBuffer);
		CTime Formatter(TimeBuffer);
		TextBuffer += Formatter.Format("%A, %B %d, %Y");

		ControlBuffer->SetWindowText(TextBuffer);		
	}
	
	TimeBuffer = UTCToSystemTime(Today);

	RosaryMystery CurrentMysterySelection = None;

	if (Today >= AshWedDay && Today < EasterDay && TimeBuffer.wDayOfWeek == 0) { //Lent and Easter are an exception
		CurrentMysterySelection = Sorrowful;
	}
	else {

		switch (TimeBuffer.wDayOfWeek) {
			case 0: //Sunday
				//are we in advent?
				//are we between epiphany and lent?
				if (Today >= Advent1stDay && Today < ChristmasDay  ||
					Today >= EpiphanyDay && Today < AshWedDay) {

					CurrentMysterySelection = Luminous;
				}
				else {
					CurrentMysterySelection = Glorious;
				}
				break;
			case 1: //Monday
				CurrentMysterySelection = Joyful;
				break;
			case 2: //Tuesday
				CurrentMysterySelection = Sorrowful;
				break;
			case 3: //Wednesday
				CurrentMysterySelection = Glorious;
				break;
			case 4: //Thursday
				CurrentMysterySelection = Luminous;
				break;
			case 5: //Friday
				CurrentMysterySelection = Sorrowful;
				break;
			case 6: //Saturday
				CurrentMysterySelection = Joyful;
				break;
		}
	}

	CString Mystery = "Today's Mystery: ";

	switch (CurrentMysterySelection) {
		case Joyful:
			Mystery += L"Joyful";

			m_Mystery1.SetWindowText("The Annunciation of Gabriel to Mary");
			m_Mystery2.SetWindowText("The Visitation of Mary to Elizabeth");
			m_Mystery3.SetWindowText("The Birth of Jesus");
			m_Mystery4.SetWindowText("The Presentation of Jesus in the Temple");
			m_Mystery5.SetWindowText("Finding Jesus in the Temple");
			break;
		case Luminous:
			Mystery += L"Luminous";

			m_Mystery1.SetWindowText("The Baptism of Jesus in the River Jordan");
			m_Mystery2.SetWindowText("The Wedding at Cana, Christ Manifested");
			m_Mystery3.SetWindowText("The Proclamation of the Kingdom of God");
			m_Mystery4.SetWindowText("The Transfiguration of Jesus");
			m_Mystery5.SetWindowText("The Last Supper, the Holy Eucharist");
			break;
		case Sorrowful:
			Mystery += L"Sorrowful";

			m_Mystery1.SetWindowText("Agony of Jesus in the Garden");
			m_Mystery2.SetWindowText("Jesus is Scourged at the Pillar");
			m_Mystery3.SetWindowText("Jesus is Crowned with Thorns");
			m_Mystery4.SetWindowText("Jesus Carries his Cross");
			m_Mystery5.SetWindowText("The Crucifixion of Jesus");
			break;
		case Glorious:
			Mystery += L"Glorious";

			m_Mystery1.SetWindowText("The Resurrection of Jesus");
			m_Mystery2.SetWindowText("The Ascension of Jesus");
			m_Mystery3.SetWindowText("The Descent of the Holy Spirit at Pentecost ");
			m_Mystery4.SetWindowText("The Assumption of Mary into Heaven");
			m_Mystery5.SetWindowText("The Coronation of Mary as Queen of Heaven and Earth");
			break;
		case None:
			break;
	}

	m_Mystery.SetWindowText(Mystery);

	if (pResult != 0) *pResult = 0;
}

long long CRosaryDlg::ComputeTimeLength(int Years, int Weeks, int Days, int Hours, int Minutes, int Seconds, int Milliseconds) {
	const long long NanoSecondsPerMilliSec = 10000;
	const long long MilliSecondsPerSecond = 1000;
	const long long SecondsPerMinute = 60;
	const long long MinutesPerHour = 60;
	const long long HoursPerDay = 24;
	const long long DaysPerWeek = 7;
	const double DaysPerYear = 365.258;

	const long long MilliVal = NanoSecondsPerMilliSec;
	const long long SecondVal = MilliVal * MilliSecondsPerSecond;
	const long long MinuteVal = SecondVal * SecondsPerMinute;
	const long long HourVal = MinuteVal * MinutesPerHour;
	const long long DayVal = HourVal * HoursPerDay;
	const long long WeekVal = DayVal * DaysPerWeek;
	const long long YearVal = static_cast<long long>(DayVal * DaysPerYear);

	return (Years * YearVal) +
		(Weeks * WeekVal) +
		(Days * DayVal) +
		(Hours * HourVal) +
		(Minutes * MinuteVal) +
		(Seconds * SecondVal) +
		(Milliseconds * MilliVal);
}

long long CRosaryDlg::SystemTimeToUTC(SYSTEMTIME* SysTime) {
	FILETIME TimeEquivalent;
	ULARGE_INTEGER I64;

	SystemTimeToFileTime(SysTime, &TimeEquivalent);
	I64.HighPart = TimeEquivalent.dwHighDateTime;
	I64.LowPart = TimeEquivalent.dwLowDateTime;

	return I64.QuadPart;
}

SYSTEMTIME CRosaryDlg::UTCToSystemTime(long long UTC) {
	FILETIME TimeEquivalent;
	SYSTEMTIME SysTime;
	ULARGE_INTEGER I64;

	I64.QuadPart = UTC;
	TimeEquivalent.dwHighDateTime = I64.HighPart;
	TimeEquivalent.dwLowDateTime = I64.LowPart;

	FileTimeToSystemTime(&TimeEquivalent, &SysTime);

	return SysTime;
}