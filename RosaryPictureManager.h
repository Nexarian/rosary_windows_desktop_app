#pragma once

#include "RosaryPicture.h"
#include <vector>

using namespace std;

typedef std::vector<RosaryPicture*> PictureCollection;
typedef PictureCollection::iterator PictureCollectionItr;
typedef PictureCollection::const_iterator PictureCollectionCItr;

class RosaryPictureManager
{
public:
	RosaryPictureManager(void);
	virtual ~RosaryPictureManager(void);

	void ClearAllPictures();

	unsigned short GetTotalPictures() const;
	RosaryPicture* GetRosaryPicture(unsigned short PictureIndex) const;

	void DrawRosaryPictures(HDC DrawDC);

	static void LoadAllPictures(RosaryPictureManager& Manager);

private:

	vector<RosaryPicture*> RosaryPictures;
};
