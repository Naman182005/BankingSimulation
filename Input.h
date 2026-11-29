#ifndef INPUT_H
#define INPUT_H

#include <string>

namespace Input
{
    std::string trim(const std::string& text);
    std::string readLine(const std::string& prompt);
    int readMenuChoice(const std::string& prompt, int minimum, int maximum);
    int readAccountNumber(const std::string& prompt);
    double readAmount(const std::string& prompt);
    std::string readPin(const std::string& prompt);
    std::string readName(const std::string& prompt);
    void pause();
    void clearScreen();
}

#endif
