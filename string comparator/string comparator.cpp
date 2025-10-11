#include <iostream>
#include <string>
#include <fstream>

std::string askForInput(std::string message) {
    std::string input;
    std::cout << message;
    std::getline(std::cin, input);
    return input;
}

std::string readFile(std::string name) {
    std::string output, full;
    std::fstream file(name);
    while (std::getline(file, output)) {
        full += output;
    }
    return full;
}

int main() {
    std::string data1, data2;
    int input, lesserSize, greaterSize, whichStringGreater, same = 0, diff = 0;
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
        data1 = readFile(askForInput("Pass path to first file: "));
        data2 = readFile(askForInput("Pass path to second file: "));
        break;
    case 1:
    default:
        data1 = askForInput("Type in first string of data: ");
        data2 = askForInput("Type in second string of data: ");
        break;
    }
    if (data1.size() >= data2.size()) {
        greaterSize = data1.size();
        lesserSize = data2.size();
        whichStringGreater = 1;
    }
    else {
        greaterSize = data2.size();
        lesserSize = data1.size();
        whichStringGreater = 2;
    }
    std::cout << "\n";
    for (int i = 0; i < greaterSize; i++) {
        if (lesserSize > i) {
            std::cout << data1[i] << " ?= " << data2[i] << ": ";
            data1[i] == data2[i] ? std::cout << "The same\n" : std::cout << "Different\n";
            data1[i] == data2[i] ? same++ : diff++;
        }
        else {
            whichStringGreater == 1 ? std::cout << data1[i] << " ?= N/A" : std::cout << "N/A ?= " << data2[i];
            std::cout << ": Different\n";
            diff++;
        }
    }
    std::cout << "\nSame characters: " << same << "\nDifferent characters:" << diff << "\n\n";
    diff == 0 ? std::cout << "Strings are the same" : std::cout << "Strings are differernt";
    std::cout << "\n";
}