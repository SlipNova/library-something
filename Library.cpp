#include "Book.cpp"
#include <vector>
#include <fstream>
#include <iostream>
#include <unordered_map>

using namespace std;

class Library {
    size_t count;
    vector <Book> Lib;
    unordered_map <string, int> check;
public:
    Library() : count(0) {}

    void addBook(const Book& B) {
        if (check.find(B.getISBN()) != check.end()) {
            cerr << "Error: Book with ISBN " << B.getISBN() << " already exists." << endl;
            return;
        } 
        Lib.push_back(B);
        check[B.getISBN()];
    }

    bool searchBook(const Book& B) {
        if (check.find(B.getISBN()) == check.end()) {
            return false;
        } 
        return true;
    }
 };

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    return 0;
}