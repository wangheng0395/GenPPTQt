#pragma once


#define CHECK_R(condition, errorMessage) \
    if (condition) { \
        qDebug() << errorMessage; \
        return; \
    }


