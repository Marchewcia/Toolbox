#include <iostream>
#include <vector>

void readData(std::vector<std::string>& types, std::vector<std::string>& names, std::string& className, bool& privateVariables, bool& getSet, bool& constructor) {
    std::cout << "Enter class name: ";
    std::cin >> className;
    std::cout << "For next questions input 1 if yes or 0 if no unless stated otherwise.\n";
    std::cout << "Do you want to have variables private?: ";
    std::cin >> privateVariables;
    std::cout << "Do you want to generate a constructor?: ";
    std::cin >> constructor;
    std::cout << "Do you want to generate a get() and set() methods?: ";
    std::cin >> getSet;
    std::cout << "Now you'll set names and types of variables, input 'con' as type to finish the setup and generate the result.";
    std::string input = "";
    while (input != "con") {
        std::cout << "\nInput type of the variable: ";
        std::cin >> input;
        if (input == "con") {
            continue;
        }
        types.push_back(input);
        std::cout << "Input name of the variable: ";
        std::cin >> input;
        names.push_back(input);
    }
}

void generateGetSet(std::vector<std::string> types, std::vector<std::string> names) {
    int i = 0;
    for (std::string type : types) {
        std::string lowercase = names[i];
        char first = toupper(names[i][0]);
        lowercase.erase(lowercase.begin());
        std::cout << "    void set" << first << lowercase << "(" << type << " " << names[i] << "){\n        this->" << names[i] << " = " << names[i] << ";\n    }\n";
        i++;
    }
    i = 0;
    std::cout << "\n";
    for (std::string type : types) {
        std::string lowercase = names[i];
        char first = toupper(names[i][0]);
        lowercase.erase(lowercase.begin());
        std::cout << "    " << type << " get" << first << lowercase << "(){\n        return this->" << names[i] << ";\n    }\n";
        i++;
    }
}

void generateConstructor(std::vector<std::string> types, std::vector<std::string> names, std::string className) {
    std::cout << "    " << className << "(";
    int i = 0;
    for (std::string type : types) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << type << " " << names[i];
        i++;
    }
    std::cout << "){\n";
    for (std::string name : names) {
        std::cout << "        this->" << name << " = " << name << ";\n";
    }
    std::cout << "    }\n";
}

void generate(std::vector<std::string> types, std::vector<std::string> names, std::string className, bool privateVariables, bool getSet, bool constructor) {
    std::cout << "class " << className << " {\n";
    privateVariables ? std::cout << "private:\n" : std::cout << "public:\n";
    int i = 0;
    for (std::string type : types) {
        std::cout << "    " << type << " " << names[i] << ";\n";
        i++;
    }
    std::cout << "\n";
    if (privateVariables) {
        std::cout << "public:\n";
    }
    if (constructor) {
        generateConstructor(types, names, className);
    }
    if (getSet) {
        generateGetSet(types, names);
    }
    std::cout << "\n};\n\n";
}

int main() {
    std::vector<std::string> types, names;
    std::string className;
    bool privateVariables, getSet, constructor;
    readData(types, names, className, privateVariables, getSet, constructor);
    std::cout << "\n\n\n";
    generate(types, names, className, privateVariables, getSet, constructor);
}

/*
std::vector<std::string> types = {"std::string", "int", "bool", "int", "std::string" , "std::string"};
std::vector<std::string> names = { "birthdate", "phoneNumber", "alive", "age", "name", "surname" };
int i = 0;
for (std::string type : types) {
    std::string lowercase = names[i];
    char first = toupper(names[i][0]);
    lowercase.erase(lowercase.begin());
    std::cout << "void set" << first << lowercase << "(" << type << " " << names[i] << "){\n    this->" << names[i] << " = " << names[i] << ";\n}\n\n";
    std::cout << type << " get" << first << lowercase << "(){\n    return this->" << names[i] << ";\n}\n\n\n";
    i++;
}
*/

/*
class Human {
private:
    std::string name;
public:
    void setName(std::string name) {
        this->name = name;
    }
    std::string getName() {
        return this->name;
    }

};
*/