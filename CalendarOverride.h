#pragma once

#include "BufferedPaint.h"

class CalendarOverride : public CDateTimeCtrl
{
public:
	CalendarOverride();
	virtual ~CalendarOverride();

protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
private:
	static BufferedPaint m_bufferedPaint;
};