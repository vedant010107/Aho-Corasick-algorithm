#include "Aho_corasick.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int main() {
    // keep input and output running smoothly
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int k;
    // read how many patterns to look for
    if (!(cin >> k)) return 0;

    vector<string> dictionary(k);
    for (int i = 0; i < k; ++i) {
        cin >> dictionary[i];
    }

    string text;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, text);

    // build the search automaton
    AhoCorasick ac;
    ac.build_trie(dictionary);
    ac.build_links();

    // search the text and print matches as they are found
    ac.search(text);

    return 0;
}