#pragma once
#include <QString>

enum class OperationType { Rename, Move, Copy };

struct FileOperation {
    OperationType type;
    QString       sourcePath;
    QString       destPath;
};
