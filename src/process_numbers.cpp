#include "process_numbers.hpp"
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

using namespace std;

void split_odd_even(istream& numbers,
                    ostream& odds,
                    ostream& evens) {

    vector<int> values{istream_iterator<int>{numbers},istream_iterator<int>{}};


	sort(values.begin(), values.end());

	copy_if(values.begin(), values.end(), ostream_iterator<int>{odds, " "}, [](int n){ return n%2 != 0;});

	odds << endl;

	copy_if(values.begin(), values.end(), ostream_iterator<int>{evens, "\n"}, [](int n){return n % 2 == 0;});


}


