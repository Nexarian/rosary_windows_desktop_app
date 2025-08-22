#include "stdafx.h"
#include "CalendarOverride.h"

BufferedPaint CalendarOverride::m_bufferedPaint;

CalendarOverride::CalendarOverride() {}

CalendarOverride::~CalendarOverride() {}

BEGIN_MESSAGE_MAP(CalendarOverride, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CalendarOverride::OnPaint() 
{
	 CPaintDC targetDC(this);
     HDC bufferedDC;
 
     if (SUCCEEDED(m_bufferedPaint.Begin(targetDC,
                                         targetDC.m_ps.rcPaint,
                                         BPBF_TOPDOWNDIB,
                                         0, // options
                                         bufferedDC)))
        {

			RECT rcClient;
			GetClientRect(&rcClient);
			PatBlt(bufferedDC, rcClient.left, rcClient.top, rcClient.right, rcClient.bottom, BLACKNESS);

            SendMessage(WM_PRINTCLIENT,
                        reinterpret_cast<WPARAM>(bufferedDC),
                        PRF_CLIENT);
 
            VERIFY(m_bufferedPaint.SetAlpha(0, UCHAR_MAX) == S_OK); // 255 = opaque
 
            // Copy buffered DC to target DC
			VERIFY(S_OK == CalendarOverride::m_bufferedPaint.End(true)); 

        }

}
