#pragma once

class BufferedPaint
{
public:
    BufferedPaint();
    virtual ~BufferedPaint();
    
    HRESULT Begin(HDC targetDC, const RECT& targetRect, BP_BUFFERFORMAT format, __in_opt BP_PAINTPARAMS* options, __out HDC& bufferedDC);
 
    HRESULT End(bool updateTargetDC);
 
    HRESULT SetAlpha(__in_opt const RECT* rect, BYTE alpha);
 
private:
    HPAINTBUFFER m_handle;
};