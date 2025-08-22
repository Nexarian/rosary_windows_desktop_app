#pragma once

enum RosaryMystery {
	Joyful,
	Luminous,
	Sorrowful,
	Glorious,
	None
};

class RosaryPicture {

	public:

		//construction
		RosaryPicture(void);
		virtual ~RosaryPicture(void);

		void SetBitmapX(int BitX);
		int GetBitmapX() const;

		void SetBitmapY(int BitY);
		int GetBitmapY() const;

		void SetBitmapHeight(int BitHeight);
		int GetBitmapHeight() const;

		void SetBitmapWidth(int BitWidth);
		int GetBitmapWidth() const;

		void SetBitmapBottom(int BitBottom);
		int GetBitmapBottom() const;

		void SetBitmapRight(int BitRight);
		int GetBitmapRight() const;

		void SetBitmapLocation(RECT NewPoint);
		RECT GetBitmapLocation() const;

		void SetSelected(bool NewSelected);
		bool GetSelected() const;

		CString GetPictureName() const;
		void SetPictureName(const CString& NewName);

		//const Prayer* GetAttachedPrayer() const;
		//void SetAttachedPrayer(const Prayer* NewPrayer);

		void DrawButton(HDC DrawDC);
		void LoadRosaryPicture(CString FileName);

	private:
		CString PictureName;
		RECT BitmapLocation;
		bool BitmapSelected;
		HBITMAP m_Bitmap;

		void ClearLoadedBitmap();
};
