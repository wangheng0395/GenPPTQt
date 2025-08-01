#pragma once

class PPTGlobal
{
public:
    ~PPTGlobal();
    PPTGlobal(const PPTGlobal&) = delete;
    PPTGlobal& operator=(const PPTGlobal&) = delete;
    static PPTGlobal& Instance();

public:
    bool wpsMode{ false };

private:
    PPTGlobal();
};


