#include "StdAfx.h"
#include "RosaryPictureManager.h"
#include <FileManager.h>


RosaryPictureManager::RosaryPictureManager(void)
{
}

RosaryPictureManager::~RosaryPictureManager(void)
{
	this->ClearAllPictures();
}

void RosaryPictureManager::ClearAllPictures() {
	for (PictureCollectionCItr PictureItr = this->RosaryPictures.begin(); PictureItr != this->RosaryPictures.end(); ++PictureItr) {
		delete *PictureItr;
	}
	this->RosaryPictures.clear();
}

unsigned short RosaryPictureManager::GetTotalPictures() const {
	return this->RosaryPictures.size();
}

RosaryPicture* RosaryPictureManager::GetRosaryPicture(unsigned short PictureIndex) const {
	if (PictureIndex < this->RosaryPictures.size()) {
		return RosaryPictures[PictureIndex];
	}
	return NULL;
}

void RosaryPictureManager::DrawRosaryPictures(HDC DrawDC) {
	RosaryPicture* PictureBuffer = NULL;
	for (std::vector<RosaryPicture*>::const_iterator DrawLoop = this->RosaryPictures.begin(); DrawLoop != this->RosaryPictures.end(); ++DrawLoop) {
		PictureBuffer = *DrawLoop;
		if (PictureBuffer != NULL) {
			PictureBuffer->DrawButton(DrawDC);
		}
	}
}

void RosaryPictureManager::LoadAllPictures(RosaryPictureManager& Manager) {
	Manager.ClearAllPictures();

	const int ImageDimension = 160;
	const int Padding = 10;

	FileManager DataLoader;
	if (!DataLoader.LoadAll("Images.mix")) {
		MessageBox(NULL, "Error: Could not find Rosary image files.", "File Not Found", MB_OK | MB_ICONEXCLAMATION);
		return;
	}

	const char* FileNameBuffer = "File.bmp.temp";
	RosaryPicture* PictureBuffer = NULL;

	for (unsigned long LoadLoop = 0; LoadLoop < DataLoader.NumberOfFiles(); ++LoadLoop) {
		DataLoader.ExtractFile(LoadLoop, FileNameBuffer);

		PictureBuffer = new RosaryPicture();

		//check to make sure memory is allocated
		if (PictureBuffer == 0) {
			MessageBox(NULL, "Unknown Memory Error!", "Error", MB_OK | MB_ICONEXCLAMATION);
			break;
		}

		PictureBuffer->LoadRosaryPicture(FileNameBuffer);

		PictureBuffer->SetBitmapWidth(ImageDimension);
		PictureBuffer->SetBitmapHeight(ImageDimension);

		PictureBuffer->SetBitmapX(Padding + (ImageDimension + Padding) * (LoadLoop % 2));
		PictureBuffer->SetBitmapY(Padding + (ImageDimension + Padding) * (LoadLoop / 2));

		PictureBuffer->SetPictureName(DataLoader.Names[LoadLoop]);

		PictureBuffer->SetSelected(false);

		Manager.RosaryPictures.push_back(PictureBuffer);
	}

	//clean up the load process
	DataLoader.Clear();
	DeleteFile(FileNameBuffer);
}