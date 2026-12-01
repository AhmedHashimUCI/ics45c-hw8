#include "compute_grades.hpp"

#include <iostream>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <tuple>

using namespace std;

void Student::compute_hw_avg(){
	if(hw.empty()){
		hw_avg = 0.0;
	}else{

		hw_avg = accumulate(hw.begin(), hw.end(), 0.0) / hw.size();
	}
	


}

void Student::compute_quiz_avg(){
	if(quiz.empty()){
		quiz_avg = 0.0;
	} else if (quiz.size() == 1){
		quiz_avg = quiz.front();

	}else {
		int lowest = *min_element(quiz.begin(), quiz.end());

        double total = accumulate(quiz.begin(), quiz.end(), 0.0);

        quiz_avg = (total - lowest) / (quiz.size() - 1);

	}


}

void Student::compute_course_score(){
	course_score = round(hw_avg * 0.30 + quiz_avg * 0.40 + final_score * 0.30);

	 if (course_score >= 97)
        course_grade = "A+";
    else if (course_score >= 93)
        course_grade = "A";
    else if (course_score >= 90)
        course_grade = "A-";
    else if (course_score >= 87)
        course_grade = "B+";
    else if (course_score >= 83)
        course_grade = "B";
    else if (course_score >= 80)
        course_grade = "B-";
    else if (course_score >= 77)
        course_grade = "C+";
    else if (course_score >= 73)
        course_grade = "C";
    else if (course_score >= 70)
        course_grade = "C-";
    else if (course_score >= 67)
        course_grade = "D+";
    else if (course_score >= 63)
        course_grade = "D";
    else if (course_score >= 60)
        course_grade = "D-";
    else
        course_grade = "F";
}

void Student::compute_grade() {
    compute_hw_avg();
    compute_quiz_avg();
    compute_course_score();
}

void Student::validate() const {
    auto check_score = [](int score) {
        if (score < 0 || score > 100) {
            throw domain_error(
                "Error: invalid percentage " + to_string(score)
            );
        }
    };

	for_each(quiz.begin(), quiz.end(), check_score);

    for_each(hw.begin(), hw.end(), check_score);

    check_score(final_score);
}


strong_ordering Student::operator<=>(const Student& other) const {
	if (last_name != other.last_name) {
        return last_name <=> other.last_name;
    }

    return first_name <=> other.first_name;

}

bool Student::operator==(const Student& other) const {

	return last_name == other.last_name && first_name == other.first_name;

}


istream& operator>>(istream& in, Student& s){
	s = Student();
	string line;
	
	while(getline(in, line) && !line.empty()){

		istringstream iss(line);
		string keyword;
		iss >> keyword;

		if (keyword == "Name") {
            iss >> s.first_name;
            getline(iss >> ws, s.last_name);
        }

        else if (keyword == "Quiz") {
            copy(istream_iterator<int>{iss},
                 istream_iterator<int>{},
                 back_inserter(s.quiz));
        }

        else if (keyword == "HW") {
            copy(istream_iterator<int>{iss},
                 istream_iterator<int>{},
                 back_inserter(s.hw));
        }

        else if (keyword == "Final") {
            iss >> s.final_score;
        }
    }

	return in;

}

ostream& operator<<(ostream& out, const Student& s){

	out << left;

	out << setw(8) << "Name:" << s.first_name << " " << s.last_name << endl;

    out << setw(8) << "HW Ave:" << s.hw_avg << endl;

    out << setw(8) << "QZ Ave:" << s.quiz_avg << endl;

    out << setw(8) << "Final:" << s.final_score << endl;

    out << setw(8) << "Total:" << s.course_score << endl;

    out << setw(8) << "Grade:" << s.course_grade << endl;

    out << endl;
	
	return out;

}




//GRADEBOOK
void Gradebook::compute_grades(){

	for_each(students.begin(), students.end(), [](Student& s){ s.compute_grade(); });

}

void Gradebook::validate() const {
	
	for_each(students.begin(), students.end(), [](const Student& s){ s.validate(); });

}


void Gradebook::sort() {
	std::sort(students.begin(), students.end());

}


istream& operator>>(istream& in, Gradebook& b){

	b.students.clear();

	copy(istream_iterator<Student>{in}, istream_iterator<Student>{}, back_inserter(b.students));


	return in;

}

ostream& operator<<(ostream& out, const Gradebook& b){

	copy(b.students.begin(), b.students.end(), ostream_iterator<Student>{out});

	return out;


}
