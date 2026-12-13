#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

bool calculate(double a, char op, double b, double &result, std::string &error) {
    switch (op) {
        case '+': result = a + b; return true;
        case '-': result = a - b; return true;
        case '*': result = a * b; return true;
        case '/':
            if (b == 0) { error = "Nie mozna dzielic przez zero"; return false; }
            result = a / b;
            return true;
        case '%':
            if (b == 0) { error = "Nie mozna obliczyc reszty przez zero"; return false; }
            result = std::fmod(a, b);
            return true;
        case '^': result = std::pow(a, b); return true;
        default:
            error = std::string("Nieznana operacja '") + op + "'.";
            return false;
    }
}

int main() {
    std::cout << "Format - <number> <operator> <number>   np: 12.5 * 4\n"
              << "Operatory: +  -  *  /  %  ^\n"
              << "Napisz 'q' zeby wyjsc.\n\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        if (line == "q" || line == "Q") break;
        if (line.find_first_not_of(" \t") == std::string::npos) continue;

        std::istringstream in(line);
        double a, b;
        char op;
        std::string extra;

        if (!(in >> a >> op >> b) || (in >> extra)) {
            std::cout << "Niepoprawny input\n";
            continue;
        }

        double result;
        std::string error;
        if (calculate(a, op, b, result, error)) {
            std::cout << "= " << result << "\n";
        } else {
            std::cout << "Error: " << error << "\n";
        }
    }

    std::cout << "Byebye\n";
    return 0;
}
