#include "compute_grades.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    try {
        ifstream input{"gradebook.txt"};
        ofstream output{"course_grades.txt"};

        Gradebook gradebook;

        input >> gradebook;

        gradebook.validate();
        gradebook.compute_grades();
        gradebook.sort();

        output << gradebook;
    }
    catch (const domain_error& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
