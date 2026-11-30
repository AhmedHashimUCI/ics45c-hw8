#include "mapset.hpp"
#include <fstream>

using namespace std;

int main() {
    ifstream document{"sample_doc.txt"};
    ifstream stopwords{"stopwords.txt"};
    ofstream output{"frequency.txt"};

    auto stops = load_stopwords(stopwords);
    auto counts = count_words(document, stops);

    output_word_counts(counts, output);
}
