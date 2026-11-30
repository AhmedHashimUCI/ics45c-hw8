#include "mapset.hpp"
#include <iostream>
#include <algorithm>
#include <iterator>
#include <cctype>

using namespace std;

string to_lowercase(const string& str){
	string result = str;

	transform(result.begin(), result.end(), result.begin(), [](char c){return tolower(c);});

	return result;



}

set<string> load_stopwords(istream& stopwords){
	set<string> result;

	transform(istream_iterator<string>{stopwords},
          istream_iterator<string>{}, inserter(result, result.end()),to_lowercase);

	return result;


}

map<string, int> count_words(istream& document, const set<string>& stopwords){
	map<string, int> result;

	for_each(istream_iterator<string>{document}, istream_iterator<string>{}, [&](const string& word){
		
		string lower = to_lowercase(word);

		if (!stopwords.contains(lower)) {
    		result[lower]++;
		}

	});

	return result;


}

void output_word_counts( const map<string, int>& word_counts, ostream& output){


	for (const auto& [word, count] : word_counts) {
    	output << word << " " << count << '\n';
	}

}
