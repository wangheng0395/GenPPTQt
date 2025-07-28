
#include <QtWidgets/QApplication>
#include <spdlog/spdlog.h>

#include <windows.h>

#include "ppt.h"

int main(int argc, char* argv[])
{
	SetConsoleOutputCP(65001);
	spdlog::set_level(spdlog::level::trace);
	spdlog::set_pattern("%^[%Y-%m-%d %H:%M:%S] [%l] %v%$");

	QApplication app(argc, argv);
	ppt window;
	//window.testPPT();
	window.testFindAllShapes();
	//window.show();
	//return app.exec();
}
