#include <iostream>
#include <limits>
#include "AVLTree.h"
#include "Trie.h"
#include "HashMap.h"
#include "FileHandler.h"

using namespace std;

void showMenu() {
    cout << "\n======= DNS Record Management System =======\n";
    cout << "Records auto-loaded from dns_records.txt\n\n";
    cout << "1. Lookup Domain\n";
    cout << "2. Add New Domain\n";
    cout << "3. Delete DNS Record\n";
    cout << "4. Show All Records\n";
    cout << "0. Exit (auto-save)\n";
    cout << "============================================\n";
    cout << "Choice: ";
}

int main() {
    AVLTree avlTree;
    Trie trie;
    HashMapCache cache(10);
    FileHandler fileHandler("dns_records.txt");

    fileHandler.loadRecords(avlTree, trie);

    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                cout << "Enter a partial or full domain (to get suggestions then search): ";
                string input;
                cin >> input;

                vector<string> suggestions = trie.getSuggestions(input);
                if (suggestions.empty()) {
                    cout << "No suggestions found for prefix: " << input << "\n";
                } else {
                    cout << "Suggestions: \n";
                    for (int i = 0; i < suggestions.size(); ++i) {
                        cout << i + 1 << ". " << suggestions[i] << "\n";
                    }
                }

                cout << "Select a suggestion by number, or type '0' to use your original input: ";
                int sel;
                cin >> sel;
                string targetDomain = input;
                if (sel > 0 && sel <= suggestions.size()) {
                    targetDomain = suggestions[sel - 1];
                }

                // Cache step 
                string cachedIp = cache.get(targetDomain);
                if (!cachedIp.empty()) {
                    cout << "FOUND IN CACHE: " << targetDomain << " -> " << cachedIp << "\n";
                } else {
                    DNSRecord* res = avlTree.searchRecord(targetDomain);
                    if (res != nullptr) {
                        cout << "FOUND IN AVL TREE: " << res->domain << " -> " << res->ip << " (" << res->type << ")\n";
                        cache.put(res->domain, res->ip);
                    } else {
                        cout << "Domain not found in DNS Records.\n";
                    }
                }
                break;
            }
            case 2: {
                string domain, ip, type;
                cout << "Enter Domain: "; cin >> domain;
                cout << "Enter IP: "; cin >> ip;
                cout << "Enter Type: "; cin >> type;
                
                avlTree.insertRecord({domain, ip, type});
                trie.insert(domain);
                cout << "Record inserted successfully! Saving to file...\n";
                fileHandler.saveRecords(avlTree);
                break;
            }
            case 3: {
                string domain;
                cout << "Enter Domain to delete: "; cin >> domain;
                
                avlTree.deleteRecord(domain);
                trie.remove(domain);
                cache.remove(domain);
                cout << "Record deleted successfully! Saving to file...\n";
                fileHandler.saveRecords(avlTree);
                break;
            }
            case 4: {
                cout << "All Records (Inorder Traversal):\n";
                cout << "DOMAIN \t\t IP \t\t TYPE\n";
                cout << "--------------------------------------------------------\n";
                avlTree.displayRecords();
                break;
            }
            case 0:
                fileHandler.saveRecords(avlTree);
                cout << "Exiting & Auto-saving records...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
