#include <iostream>
#include <string>

using namespace std;

class Book {
    string TITLE;
    string AUTHOR;
    string ISBN;
    double PRICE;
    string COUNTRY;
    int AGE;
    int RATING;
public:
    Book(string TITLE, string AUTHOR, string ISBN, double PRICE, string COUNTRY, int AGE, int RATING) 
        : TITLE(TITLE), AUTHOR(AUTHOR), ISBN(ISBN), PRICE(PRICE), COUNTRY(COUNTRY), AGE(AGE), RATING(RATING) {}

    string getTitle() const { return TITLE; }
    string getAuthor() const { return AUTHOR; }
    string getISBN() const { return ISBN; }
    double getPrice() const { return PRICE; }
    string getCountry() const { return COUNTRY; }
    int getAge() const { return AGE; }
    int getRating() const { return RATING; }

    void setTitle(const string& TITLE) { this->TITLE = TITLE; }
    void setAuthor(const string& AUTHOR) { this->AUTHOR = AUTHOR; }
    void setIsbn(const string& ISBN) { this->ISBN = ISBN; }
    void setPrice(double PRICE) { this->PRICE = PRICE; }
    void setCountry(const string& COUNTRY) { this->COUNTRY = COUNTRY; }
    void setAge(int AGE) { this->AGE = AGE; }
    void setRating(int RATING) { this->RATING = RATING; }

    friend ostream& operator<<(ostream& os, const Book& book);
};

ostream& operator<<(ostream& os, const Book& book) {
    os << "Title: " << book.getTitle() << "\n"
       << "Author: " << book.getAuthor() << "\n"
       << "ISBN: " << book.getISBN() << "\n"
       << "Price: $" << book.getPrice() << "\n"
       << "Country: " << book.getCountry() << "\n"
       << "Age: " << book.getAge() << " years\n"
       << "Rating: " << book.getRating() << " stars\n";
    return os;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    return 0;
}
