#include <string>
#include <iostream>
#include <lang_det.h>

using lang_det::detector;
using std::string;
using std::cout;

int main() {

    const auto detector = detector::load("n-grams.txt");

    {
        const auto lang = detector->detect("Some english text to analyze.");
        cout << "(" << lang << ") " << detector->language_name(lang) << std::endl;
    }
    {
        const auto lang = detector->detect("Ora del testo in italiano.");
        cout << "(" << lang << ") " << detector->language_name(lang) << std::endl;
    }
}