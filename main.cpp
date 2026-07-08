
#include <search.h>
#include <iostream>
using namespace std;

int main() {
    cout << "=== Mini Search Engine ===\n";
    cout << "Indexing files...\n";

    Search engine;

    cout << "Indexing complete. Type a word to search (or 'exit' to quit).\n\n";

    string query;
    while (true) {
        cout << "Search: ";
        getline(cin, query);

        if (query == "exit" || query == "quit") {
            cout << "Goodbye!\n";
            break;
        }

        if (query.empty()) {
            continue;
        }

        engine.adv_search(query);
        cout << "\n";
    }

    return 0;
}