// Option 2 (Advanced): Console Music Player.

#include <iostream>
#include "app.h"
#include "Calculator/Calculator.h"

int RunApp(int argc, char* argv[]) {

    Calculator calculator;
    bool active = true;
    int choice = -1;
    std::string varName;
    double varValue = -1;
    std::string expression;


    while (active) {
        std::cout << "Interpreted Calculator" << std::endl;
        std::cout << "Select an option:" << std::endl;
        std::cout << "1. Add variable" << std::endl;
        std::cout << "2. Calculate expression" << std::endl;
        std::cout << "3. Exit" << std::endl;

        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Enter variable name: ";
                std::cin >> varName;
                std::cout << "Enter variable value: " << std::endl;
                std::cout << varName << " = ";
                std::cin >> varValue;
                calculator.SetVariable(varName, varValue);
                break;
            case 2:
                std::cout << "Enter expression to calculate: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, expression);
                try {
                    double result = calculator.Calculate(expression);
                    std::cout << "Result = " << result << std::endl;
                } catch (std::exception& e) {
                    std::cout << e.what() << std::endl;
                }

                break;
            case 3:
                std::cout << "Exiting..." << std::endl;
                active = false;
                break;
                default: std::cout << "Invalid choice" << std::endl;
        }
    }



	return 0;
}