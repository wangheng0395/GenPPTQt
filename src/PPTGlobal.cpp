#include "PPTGlobal.h"



PPTGlobal::~PPTGlobal()
{
}

PPTGlobal& PPTGlobal::Instance()
{
    static PPTGlobal instance;
    return instance;
}

PPTGlobal::PPTGlobal()
{
}