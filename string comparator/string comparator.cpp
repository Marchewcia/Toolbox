#include <iostream>
#include <string>
#include <fstream>

std::string askForInput(std::string message) {
    std::cout << message;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void inputDataFromFile(std::string& data1, std::string& data2) {
    std::string output, full;
    std::fstream file1(askForInput("Pass path to first file: "));
    while (std::getline(file1, output)) {
        full += output;
    }
    data1 = full;
    std::fstream file2(askForInput("Pass path to second file: "));
    while (std::getline(file2, output)) {
        full += output;
    }
    data2 = full;
}

int main() {
    std::string data1, data2;
    int input;
    do {
        try {
            input = std::stoi(askForInput("Do you want to pass data directly(1) or from file(2)?: "));
            break;
        }
        catch (const std::invalid_argument&) {
            std::cout << "Invalid option, try again\n";
        }
    } while (true);
    switch (input) {
    case 2:
        inputDataFromFile(data1, data2);
    case 1:
    default:
        data1 = askForInput("Type in first string of data: ");
        data2 = askForInput("Type in second string of data: ");
    }
    int size, same = 0, diff = 0;
    data1.size() >= data2.size() ? size = data1.size() - 1 : size = data2.size() - 1;
    for (int i = 0; i < size; i++) {
        //add protection for out of scope;
        std::cout << data1[i] << "?=" << data2[i] << ": ";
        data1[i] == data2[i] ? std::cout << "The same\n" : std::cout << "Different\n";
        data1[i] == data2[i] ? same++ : diff++;
    }
    std::cout << "\nSame characters: " << same << "\nDifferent characters:" << diff << "\n\n";
    diff == 0 ? std::cout << "Strings are the same" : std::cout << "Strings are differernt";
    std::cout << "\n";
}