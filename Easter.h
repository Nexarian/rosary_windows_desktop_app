#pragma once

class Easter
{
public:
	Easter(void);
	virtual ~Easter(void);

	SYSTEMTIME GetEaster(int Year);

private:

	void PaschalFullMoon(int Year, int &Paschal, int &Dominical);
};
