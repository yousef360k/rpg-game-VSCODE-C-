#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

int readIntInRange(const std::string& prompt, int minVal, int maxVal);
std::string readNonEmptyLine(const std::string& prompt);

#endif
