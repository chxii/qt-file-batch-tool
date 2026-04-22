#pragma once
#include <QString>

struct RenameRule {
    QString prefix;
    QString suffix;
    QString regexFind;
    QString regexReplace;
    int     numberingStart   = -1;  // -1 = disabled
    int     numberingPadding = 3;   // digits: 3 → "001"
    QString filter;                 // glob, e.g. "*.jpg;*.png"
};
