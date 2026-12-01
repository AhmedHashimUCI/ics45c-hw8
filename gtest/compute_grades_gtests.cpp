#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <string>

#include "compute_grades.hpp"

using namespace std;


TEST(StudentTests, HomeworkAverage) {
    istringstream input{"HW 80 90 100\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("HW Ave: 90\n"), string::npos);
}

TEST(StudentTests, DecimalHomeworkAverage) {
    istringstream input{"HW 80 90 95 100\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("HW Ave: 91.25\n"), string::npos);
}

TEST(StudentTests, EmptyHomework) {
    istringstream input{"HW\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("HW Ave: 0\n"), string::npos);
}

TEST(StudentTests, SingleHomework) {
    istringstream input{"HW 85\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("HW Ave: 85\n"), string::npos);
}

TEST(StudentTests, DropLowestQuiz) {
    istringstream input{"Quiz 100 90 80 10\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 90\n"), string::npos);
}

TEST(StudentTests, SingleQuiz) {
    istringstream input{"Quiz 85\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 85\n"), string::npos);
}

TEST(StudentTests, EmptyQuiz) {
    istringstream input{"Quiz\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 0\n"), string::npos);
}

TEST(StudentTests, DuplicateLowestQuiz) {
    istringstream input{"Quiz 20 20 100\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 60\n"), string::npos);
}

TEST(StudentTests, TwoQuizzes) {
    istringstream input{"Quiz 30 100\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 100\n"), string::npos);
}

TEST(StudentTests, IdenticalQuizzes) {
    istringstream input{"Quiz 80 80 80 80\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 80\n"), string::npos);
}

TEST(StudentTests, DecimalQuizAverage) {
    istringstream input{"Quiz 10 80 90 95 100\n\n"};

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(out.str().find("QZ Ave: 91.25\n"), string::npos);
}

void check_letter_grade(int score, const string& expected) {
    istringstream input{
        "HW " + to_string(score) + "\n" +
        "Quiz " + to_string(score) + "\n" +
        "Final " + to_string(score) + "\n\n"
    };

    Student s;
    input >> s;
    s.compute_grade();

    ostringstream out;
    out << s;

    EXPECT_NE(
        out.str().find("Grade:  " + expected + "\n"),
        string::npos
    ) << "Incorrect letter grade for score " << score;
}

TEST(ValidationTests, ValidScores) {
    istringstream input{
        "Quiz 0 50 100\n"
        "HW 0 50 100\n"
        "Final 100\n\n"
    };

    Student s;
    input >> s;

    EXPECT_NO_THROW(s.validate());
}

TEST(ValidationTests, NegativeQuiz) {
    istringstream input{"Quiz -1 90\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, QuizAbove100) {
    istringstream input{"Quiz 101\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, NegativeHomework) {
    istringstream input{"HW -1\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, HomeworkAbove100) {
    istringstream input{"HW 101\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, NegativeFinal) {
    istringstream input{"Final -1\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, FinalAbove100) {
    istringstream input{"Final 101\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(ValidationTests, ExactErrorMessage) {
    istringstream input{"Quiz 106\n\n"};

    Student s;
    input >> s;

    try {
        s.validate();
        FAIL() << "Expected domain_error";
    }
    catch (const domain_error& e) {
        EXPECT_STREQ(
            e.what(),
            "Error: invalid percentage 106"
        );
    }
}

TEST(ValidationTests, InvalidDroppedQuiz) {
    istringstream input{"Quiz -10 90 100\n\n"};

    Student s;
    input >> s;

    EXPECT_THROW(s.validate(), domain_error);
}

TEST(StudentComparisonTests, CompareLastName) {
    istringstream input1{"Name Lisa Simpson\n\n"};
    istringstream input2{"Name Ned Flanders\n\n"};

    Student a, b;

    input1 >> a;
    input2 >> b;

    EXPECT_TRUE(b < a);
    EXPECT_TRUE(a > b);
}

TEST(StudentComparisonTests, CompareFirstName) {
    istringstream input1{"Name Bart Simpson\n\n"};
    istringstream input2{"Name Lisa Simpson\n\n"};

    Student a, b;

    input1 >> a;
    input2 >> b;

    EXPECT_TRUE(a < b);
    EXPECT_TRUE(b > a);
}

TEST(StudentComparisonTests, EqualNames) {
    istringstream input1{"Name Lisa Simpson\n\n"};
    istringstream input2{"Name Lisa Simpson\n\n"};

    Student a, b;

    input1 >> a;
    input2 >> b;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(a >= b);
}

TEST(StudentComparisonTests, DifferentNames) {
    istringstream input1{"Name Bart Simpson\n\n"};
    istringstream input2{"Name Lisa Simpson\n\n"};

    Student a, b;

    input1 >> a;
    input2 >> b;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(StudentComparisonTests, LastNameHasPriority) {
    istringstream input1{"Name Aaron Simpson\n\n"};
    istringstream input2{"Name Zach Flanders\n\n"};

    Student a, b;

    input1 >> a;
    input2 >> b;

    EXPECT_TRUE(b < a);
}
