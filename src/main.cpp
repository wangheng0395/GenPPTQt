
#include <iostream>

#include <QCoreApplication>
#include <spdlog/spdlog.h>
#include <QScopeGuard>
#include <QLoggingCategory>

#include <windows.h>
#include <objbase.h>


#include "ppt.h"
#include "GenPPT.h"

void test_bible(); // Bible.cpp
void test_plan();  //Plan.cpp
void test_wps_word(); //wps.cpp
void test_wps_ppt();  //wps.cpp
void test_get_shige(); // GenPPT.cpp
void test_bible_record(); //BibleRecord.cpp
int main(int argc, char* argv[])
{
	SetConsoleOutputCP(65001);
	spdlog::set_level(spdlog::level::trace);
	spdlog::set_pattern("%^[%Y-%m-%d %H:%M:%S] [%l] %v%$");

	QCoreApplication app(argc, argv);

	CoInitialize(NULL);
	auto guard = qScopeGuard([]() {
		CoUninitialize();
		});

	QLoggingCategory::setFilterRules("*.debug=false");


	//ppt window;
	//window.testPPT();
	//window.testFindAllShapes();
	//window.testReplaceText();

	//test_bible();
	//test_plan();
	//test_wps_ppt();
	//test_get_shige();

	//test_bible_record();

	GenPPT();

	std::cout << "按任意键继续......\n";
	std::cin.get();
}
