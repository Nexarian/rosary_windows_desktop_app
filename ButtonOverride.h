#pragma once

#include "BufferedPaint.h"

class ButtonOverride : public CButton
{
public:
	ButtonOverride();
	virtual ~ButtonOverride();

protected:

	afx_msg void OnPaint();

	DECLARE_MESSAGE_MAP()
private:
	static BufferedPaint m_bufferedPaint;
};