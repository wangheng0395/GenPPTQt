#include "ppt.h"
#include <QtWidgets/QApplication>

int main(int argc, char* argv[])
{
	QApplication app(argc, argv);
	ppt window;
	//window.testPPT();
	window.testFindAllShapes();
	//window.show();
	//return app.exec();
}
