#include "Input.h"

#include "Authentication.h"

#include <cctype>
#include <cstdlib>
#include <iostream>

namespace
{
    bool isDigitsOnly(const std::string& text)
    {
        if (text.empty())
        {
            return false;
        }
        for (char character : text)
        {
            if (!std::isdigit(static_cast<unsigned char>(character)))
            {
                return false;
            }
        }
        return true;
    }

    bool parseAmount(const std::string& text, double& value)
    {
        std::size_t index = 0;
        if (!text.empty() && text[0] == '-')
        {
            index = 1;
        }

        int integerDigits = 0;
        int fractionDigits = 0;
        bool seenDot = false;

        for (; index < text.size(); ++index)
        {
            char character = text[index];
            if (std::isdigit(static_cast<unsigned char>(character)))
            {
                if (seenDot)
                {
                    ++fractionDigits;
                }
                else
                {
                    ++integerDigits;
                }
            }
            else if (character == '.' && !seenDot)
            {
                seenDot = true;
            }
            else
            {
                return false;
            }
        }

        if (integerDigits == 0 && fractionDigits == 0)
        {
            return false;
        }
        if (integerDigits > 9 || fractionDigits > 2)
        {
            return false;
        }

        value = std::stod(text);
        return true;
    }
}

namespace Input
{
    std::string trim(const std::string& text)
    {
        const std::string whitespace = " \t\r\n";
        std::size_t first = text.find_first_not_of(whitespace);
        if (first == std::string::npos)
        {
            return "";
        }
        std::size_t last = text.find_last_not_of(whitespace);
        return text.substr(first, last - first + 1);
    }

    std::string readLine(const std::string& prompt)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::cout << "\nInput closed. Exiting the program.\n";
            std::exit(0);
        }
        return trim(line);
    }

    int readMenuChoice(const std::string& prompt, int minimum, int maximum)
    {
        while (true)
        {
            std::string text = readLine(prompt);
            if (isDigitsOnly(text) && text.size() <= 3)
            {
                int choice = std::stoi(text);
                if (choice >= minimum && choice <= maximum)
                {
                    return choice;
                }
            }
            std::cout << "Invalid choice. Please enter a number from " << minimum << " to " << maximum << ".\n";
        }
    }

    int readAccountNumber(const std::string& prompt)
    {
        while (true)
        {
            std::string text = readLine(prompt);
            if (isDigitsOnly(text) && text.size() <= 9)
            {
                int number = std::stoi(text);
                if (number > 0)
                {
                    return number;
                }
            }
            std::cout << "Invalid account number. Please enter digits only.\n";
        }
    }

    double readAmount(const std::string& prompt)
    {
        while (true)
        {
            std::string text = readLine(prompt);
            double value = 0.0;
            if (parseAmount(text, value))
            {
                return value;
            }
            std::cout << "Invalid amount. Enter a number such as 1500 or 1500.50.\n";
        }
    }

    std::string readPin(const std::string& prompt)
    {
        while (true)
        {
            std::string pin = readLine(prompt);
            if (Authentication::isValidPinFormat(pin))
            {
                return pin;
            }
            std::cout << "The PIN must be exactly 4 digits.\n";
        }
    }

    std::string readName(const std::string& prompt)
    {
        while (true)
        {
            std::string name = readLine(prompt);
            bool validCharacters = true;
            for (char character : name)
            {
                if (!std::isalpha(static_cast<unsigned char>(character)) && character != ' ')
                {
                    validCharacters = false;
                }
            }

            if (name.size() >= 2 && name.size() <= 40 && validCharacters)
            {
                return name;
            }
            std::cout << "The name must have 2 to 40 characters and contain only letters and spaces.\n";
        }
    }

    void pause()
    {
        readLine("\nPress Enter to continue...");
    }

    void clearScreen()
    {
#ifdef _WIN32
        std::system("cls");
#else
        std::system("clear");
#endif
    }
}
