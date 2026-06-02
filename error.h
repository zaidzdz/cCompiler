#include <string>
#include <iostream>

enum ErrorType {
    MISSING_SEMICOLON
};
static const std::string ErrorTypeStrings[] = {
  "Missing Semicolon",
};

class Error {
    private:
    ErrorType   type;
    int         line;
    int         column;
    public:
    Error(ErrorType type, int line, int column)
            : type(type), line(line), column(column) {}
    void print() const
    {
        std::cout << "________________________________________\n" << "\033[31m" << "ERROR | Line " << line << ":" << column
                    << " | " << ErrorTypeStrings[MISSING_SEMICOLON] << "\n" << "\033[0m";
    }
};
