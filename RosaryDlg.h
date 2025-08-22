// RosaryDlg.h : header file
//

#pragma once
#include "RosaryPicture.h"
#include "PhysicalRosary.h"
#include "PrayerManager.h"

#include "ButtonOverride.h"
#include "CalendarOverride.h"


#include <vector>
#include "afxwin.h"
using namespace std;




// CRosaryDlg dialog
class CRosaryDlg : public CDialog
{
// Construction
public:
	CRosaryDlg(CWnd* pParent = NULL);	// standard constructor
	virtual ~CRosaryDlg();

// Dialog Data
	enum { IDD = IDD_ROSARY_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedNext();
	afx_msg void OnBnClickedPrevious();
	afx_msg void OnStnClickedPrayer();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);



	DECLARE_MESSAGE_MAP()
private:

	void MainDraw();
	void PictureDraw();
	void DateDraw();

	long long SystemTimeToUTC(SYSTEMTIME* SysTime);
	SYSTEMTIME UTCToSystemTime(__int64 UTC);

	long long ComputeTimeLength(int Years = 0, int Weeks = 0, int Days = 0, int Hours = 0, int Minutes = 0, int Seconds = 0, int Milliseconds = 0);
	int DayOfWeek(int y, int m, int d);

	bool IsCompositionEnabled() const;
	afx_msg void OnCompositionChanged();

	PhysicalRosary RosaryDraw;
	RosaryPictureManager RosaryPictures;
	PrayerManager RosaryPrayerManager;

	CFont StaticFont;
	CFont DateFont;
	CBrush StaticBrush;
	HTHEME m_hTheme;

public:
	// The calendar used for selecting the date
	//CMonthCalCtrl m_Calendar;
	afx_msg void OnMcnSelchangeMonthcalendar(NMHDR *pNMHDR, LRESULT *pResult);

	CStatic m_Mystery;
	CStatic m_Prayer;
	CStatic m_Easter;
	CStatic m_Advent;
	CStatic m_AshWednesday;
	CStatic m_Christmas;
	CStatic m_Ascension;
	CStatic m_Pentecost;
	CStatic m_Mystery1;
	CStatic m_Mystery2;
	CStatic m_Mystery3;
	CStatic m_Mystery4;
	CStatic m_Mystery5;

	long RosaryPosition;
	long RosaryDecade;

	bool _CoreIncrementDecrement(int Number);
	bool IncrementDecrementUpdateUI(bool Increment, int Number);
	void IncrementDecrementRosaryDecade(bool Increment);
	void IncrementDecrementRosaryPosition(bool Increment);

	void SelectPrayerBasedOnBead(BeadPtr SelectBead);

	MARGINS m_AeroGlassArea;

	CButton m_PreviousButton;
	CButton m_NextButton;
	CButton m_PreviousDecadeButtron;
	CButton m_NextDecadeButton;
	CMonthCalCtrl m_CalendarControl;

	ButtonOverride m_PreviousOverride;
	ButtonOverride m_NextOverride;
	ButtonOverride m_PreviousDecadeOverride;
	ButtonOverride m_NextDecadeOverride;
	CalendarOverride m_CalendarOverride;

	//this is so that we have a buffer that can be accessed, whether or not the calendar control is
	//overriden or not
	CDateTimeCtrl* m_Calendar;
	afx_msg void OnBnClickedPrevious2();
	afx_msg void OnBnClickedNext2();
	
};
