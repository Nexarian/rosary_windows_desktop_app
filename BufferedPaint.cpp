#include "stdafx.h"
#include "Rosary.h"
#include "BufferedPaint.h"


BufferedPaint::BufferedPaint() :
    m_handle(0)
{
    VERIFY(S_OK == CRosaryApp::BufferedPaintInitialize()());
}

BufferedPaint::~BufferedPaint()
{
    VERIFY(S_OK == (CRosaryApp::BufferedPaintUnInitialize())());
}

HRESULT BufferedPaint::Begin(HDC targetDC,
              const RECT& targetRect,
              BP_BUFFERFORMAT format,
              __in_opt BP_PAINTPARAMS* options,
              __out HDC& bufferedDC)
{
    ASSERT(0 == m_handle);

    m_handle = CRosaryApp::BufferedPaintBegin()(targetDC,
                                    &targetRect,
                                    format,
                                    options,
                                    &bufferedDC);

    HRESULT result = S_OK;

    if (0 == m_handle)
    {
        result = HRESULT_FROM_WIN32(::GetLastError());
    }

    return result;
}

HRESULT BufferedPaint::End(bool updateTargetDC)
{
    ASSERT(0 != m_handle);

    HRESULT result = CRosaryApp::BufferedPaintEnd()(m_handle,
                                        updateTargetDC);

    m_handle = 0;
    return result;
}

HRESULT BufferedPaint::SetAlpha(__in_opt const RECT* rect, BYTE alpha)
{
    ASSERT(0 != m_handle);

    return CRosaryApp::SetBufferedPaintAlpha()(m_handle, rect, alpha);
}
 