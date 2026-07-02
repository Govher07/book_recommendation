#ifndef BOOKLIST_H
#define BOOKLIST_H
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
using namespace std;

/**
 *This header files holds the struct of book with holds ISBN, Author name, title of the book
 *and the year the book was published.
 *gets the books list from the external file, adds books, keeps the track of books
 *and by the isbn gets the name of the book
 *
 */
struct Book {
    int ISBN;                    //holds the ISBN number of book
    string author;               //to hold the name of the author
    string title;                //title of the book
    int year;                    //published year of the book
};

class BookList {
private:
    Book* books;            // An array to hold the data from the input file
    int MAX_BOOKS;          // The capacity of space for books
    int numberOfBooks;      // Actual number of books from the file

public:
    BookList();            //constructor that doesn't pass any parameters
    ~BookList();           //Destructor of the construtor

    void addBook(string author, string title, int year);      //function to add a book
    void loadBooks(const string &filename);                   //loads books from external file
    int getNumberOfBooks() const;                             //gets the number of books
    void getBookName(string bookName);                        //gets the name of the book

    // Add const qualifier to ensure it can be called on a const object
    const Book& getBookById(int id) const;  // <-- The only change here
};

#endif //BOOKLIST_H
