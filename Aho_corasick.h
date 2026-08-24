#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

// a node in the trie
struct Node {
    Node* links[26] = {nullptr};
    Node* suffix_link = nullptr;
    Node* output_link = nullptr;
    vector<int> pattern_ids;

    // check whether this character has a matching edge
    bool contains(char c) {
        return links[c - 'a'] != nullptr;
    }
};

class AhoCorasick {
private:
    Node* root;
    vector<string> patterns;

public:
    AhoCorasick() {
        root = new Node();
    }

    // build the trie from the dictionary
    void build_trie(const vector<string>& dictionary) {
        patterns = dictionary;
        for (size_t i = 0; i < patterns.size(); i++) {
            Node* curr = root;
            for (char c : patterns[i]) {
                if (!curr->contains(c)) {
                    curr->links[c - 'a'] = new Node();
                }
                curr = curr->links[c - 'a'];
            }
            curr->pattern_ids.push_back(i); // keep every pattern ending here
        }
    }

    // build suffix and output links with bfs
    void build_links() {
        queue<Node*> q;
        
        // start with the root's immediate children
        for (int i = 0; i < 26; i++) {
            if (root->links[i] != nullptr) {
                root->links[i]->suffix_link = root;
                // the root's children do not need output links
                q.push(root->links[i]);
            }
        }

        // process the remaining levels with bfs
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();

            for (int i = 0; i < 26; i++) {
                if (curr->links[i] != nullptr) {
                    Node* child = curr->links[i];
                    char c = i + 'a';
                    
                    // find the longest possible suffix
                    Node* tmp = curr->suffix_link;
                    while (tmp != root && !tmp->contains(c)) {
                        tmp = tmp->suffix_link;
                    }
                    if (tmp->contains(c)) {
                        child->suffix_link = tmp->links[i];
                    } else {
                        child->suffix_link = root;
                    }

                    // connect to the next pattern found through the suffix link
                    if (!child->suffix_link->pattern_ids.empty()) {
                        child->output_link = child->suffix_link; // the suffix is a complete word
                    } else {
                        child->output_link = child->suffix_link->output_link; // inherit the suffix's output link
                    }

                    q.push(child);
                }
            }
        }
    }

    // search the text for all dictionary patterns
    void search(string text) {
        Node* curr = root;
        
        for (size_t i = 0; i < text.size(); i++) {
            char c = text[i];

            if (c < 'a' || c > 'z') {
                curr = root;
                continue;
            }
            
            // follow the current character, falling back through suffix links
            while (curr != root && !curr->contains(c)) {
                curr = curr->suffix_link;
            }
            
            if (curr->contains(c)) {
                curr = curr->links[c - 'a'];
            }
            
            // collect any patterns ending at this position
            Node* match = curr;
            
            // follow the output link when the current node is not a word
            if (match->pattern_ids.empty()) {
                match = match->output_link;
            }
            
            // print the rest of the matching suffix chain
            while (match != nullptr && match != root) {
                // print the pattern itself instead of its id
                for (int pattern_id : match->pattern_ids) {
                    cout << "Match: '" << patterns[pattern_id]
                         << "' ends at index " << i << "\n";
                }
                match = match->output_link;
            }
        }
    }
};