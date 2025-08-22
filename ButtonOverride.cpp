#include "stdafx.h"
#include "ButtonOverride.h"

BufferedPaint ButtonOverride::m_bufferedPaint;

ButtonOverride::ButtonOverride() {}

ButtonOverride::~ButtonOverride() {}

BEGIN_MESSAGE_MAP(ButtonOverride, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()

void ButtonOverride::OnPaint() 
{
	 CPaintDC targetDC(this);
     HDC bufferedDC;
 
     if (SUCCEEDED(m_bufferedPaint.Begin(targetDC,
                                         targetDC.m_ps.rcPaint,
                                         BPBF_TOPDOWNDIB,
                                         0, // options
                                         bufferedDC)))
        {
            SendMessage(WM_PRINTCLIENT,
                        reinterpret_cast<WPARAM>(bufferedDC),
                        PRF_CLIENT);
 
            VERIFY(m_bufferedPaint.SetAlpha(0, UCHAR_MAX) == S_OK); // 255 = opaque
 
            // Copy buffered DC to target DC
			VERIFY(S_OK == ButtonOverride::m_bufferedPaint.End(true)); 
        }
}