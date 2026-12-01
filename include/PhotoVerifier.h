#pragma once
#include "Quest.h"
#include <string>

class PhotoVerifier {
public:
    // Заглушка: файл існує і має .jpg/.jpeg/.png.
    // У .cpp — місце для реального ШІ-API.
    bool verify(const std::string& imagePath, const Quest& quest) const;
};
