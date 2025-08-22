#include "StdAfx.h"
#include "RosaryPicture.h"

RosaryPicture::RosaryPicture(void)
{
	ZeroMemory(&BitmapLocation, sizeof(RECT));
	m_Bitmap = NULL;
}

RosaryPicture::~RosaryPicture(void)
{
	this->ClearLoadedBitmap();
}

void RosaryPicture::ClearLoadedBitmap() {
	if (this->m_Bitmap != NULL) {
		DeleteObject(static_cast<HGDIOBJ>(m_Bitmap));
		this->m_Bitmap = NULL;
	}
}

void RosaryPicture::SetBitmapX(int BitX) {
	int WidthBuffer = this->GetBitmapWidth();
	BitmapLocation.left = BitX;
	SetBitmapWidth(WidthBuffer);
}
int RosaryPicture::GetBitmapX() const {
	return BitmapLocation.left;
}

void RosaryPicture::SetBitmapY(int BitY) {
	int HeightBuffer = this->GetBitmapHeight();
	BitmapLocation.top = BitY;
	SetBitmapHeight(HeightBuffer);
}
int RosaryPicture::GetBitmapY() const {
	return BitmapLocation.top;
}

void RosaryPicture::SetBitmapHeight(const int BitHeight) {
	this->BitmapLocation.bottom = this->BitmapLocation.top + BitHeight;
}
int RosaryPicture::GetBitmapHeight() const {
	return this->BitmapLocation.bottom - this->BitmapLocation.top;
}

void RosaryPicture::SetBitmapWidth(const int BitWidth) {
	this->BitmapLocation.right = this->BitmapLocation.left + BitWidth;
}
int RosaryPicture::GetBitmapWidth() const {
	return this->BitmapLocation.right - this->BitmapLocation.left;
}
void RosaryPicture::SetBitmapBottom(const int BitBottom) {
	this->BitmapLocation.bottom = BitBottom;
}
int RosaryPicture::GetBitmapBottom() const {
	return this->BitmapLocation.bottom;
}
void RosaryPicture::SetBitmapRight(const int BitRight) {
	this->BitmapLocation.right = BitRight;
}
int RosaryPicture::GetBitmapRight() const {
	return this->BitmapLocation.right;
}
void RosaryPicture::SetBitmapLocation(const RECT NewPoint) {
	BitmapLocation = NewPoint;
}
RECT RosaryPicture::GetBitmapLocation() const {
	return BitmapLocation;
}
void RosaryPicture::SetSelected(const bool NewSelected) {
	this->BitmapSelected = NewSelected;
}
bool RosaryPicture::GetSelected() const {
	return this->BitmapSelected;
}

CString RosaryPicture::GetPictureName() const {
	return this->PictureName;
}
void RosaryPicture::SetPictureName(const CString& NewName) {
	this->PictureName = NewName;
}

void RosaryPicture::DrawButton(const HDC DrawDC) {
	//get information about the bitmap
	BITMAP ImageProperties;
	GetObject(m_Bitmap, sizeof(ImageProperties), &ImageProperties);
	//create a DC and load the bitmap to into it
	HDC BitmapDC = CreateCompatibleDC(DrawDC);
	//select the bitmap into the bitmap device context
	HBITMAP OldBitmap = (HBITMAP)SelectObject(BitmapDC, m_Bitmap);

	//make sure the stretching looks good
	SetStretchBltMode(DrawDC, COLORONCOLOR);
	SetBrushOrgEx(DrawDC, 0, 0, NULL);

	if (this->BitmapSelected) {
		const unsigned short PenWidth = 5;
		//draw the picture with a red rectangle around it
		HPEN DrawPen = CreatePen(PS_SOLID, PenWidth, RGB(255, 0, 0));

		HPEN OldPen = (HPEN)SelectObject(DrawDC, (HGDIOBJ)DrawPen);

		Rectangle(DrawDC, GetBitmapX(), GetBitmapY(), GetBitmapRight(), GetBitmapBottom());

		StretchBlt(DrawDC, GetBitmapX() + PenWidth, GetBitmapY() + PenWidth, GetBitmapWidth() - 2 * PenWidth, GetBitmapHeight() - 2 * PenWidth, BitmapDC, 0, 0, ImageProperties.bmWidth, ImageProperties.bmHeight, SRCCOPY);

		SelectObject(DrawDC, (HGDIOBJ)OldPen);

		DeleteObject(DrawPen);
	}
	else {
		//simply draw the picture
		StretchBlt(DrawDC, GetBitmapX(), GetBitmapY(), GetBitmapWidth(), GetBitmapHeight(), BitmapDC, 0, 0, ImageProperties.bmWidth, ImageProperties.bmHeight, SRCCOPY);
	}

	SelectObject(BitmapDC, (HGDIOBJ)OldBitmap);

	//clean up by deleting the objects
	DeleteDC(BitmapDC);	
}

void RosaryPicture::LoadRosaryPicture(CString FileName) {
	m_Bitmap = static_cast<HBITMAP>(LoadImage(NULL, FileName.GetString(), IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_DEFAULTSIZE));
}