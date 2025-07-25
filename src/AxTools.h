#pragma once

class QAxObject;

namespace AxTools
{
	bool isSlide(QAxObject* obj);
	void clearSlide(QAxObject* obj);
	double cm(double in);
	double inch(double in);
}




