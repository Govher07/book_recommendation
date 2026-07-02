//
// Created by TmStore on 21.04.2025.
//

#include "../include/BookList.h"

BookList:: BookList()
{
    MAX_BOOKS = 100;
    numberOfBooks = 0;
    books = new Book [MAX_BOOKS];
}

BookList:: ~BookList()
{
    delete []books;
}

void BookList::addBook(string author, string title, int year)
{
    if (numberOfBooks == MAX_BOOKS)
    {
        MAX_BOOKS *= 2;
        Book* temp = new Book[MAX_BOOKS];
        for (int i = 0; i < numberOfBooks; i++)
        {
            temp[i] = books[i];
        }
        delete[] books;
        books = temp;
    }
    // Assign ISBN based on index (no off-by-one error)
    books[numberOfBooks].ISBN = numberOfBooks+1;  // Correctly align ISBN with the index
    books[numberOfBooks].author = author;
    books[numberOfBooks].title = title;
    books[numberOfBooks].year = year;
    numberOfBooks++;
}


void BookList:: loadBooks(const string &filename)
{
    ifstream file(filename);

    if (!file) {
        cerr << "Error opening file: " << endl;
    }

    string line;
    // Read each line from the file
    while (getline(file, line)) {
        if (numberOfBooks < MAX_BOOKS) {
            stringstream ss(line);
            string author, title, year;

            // Read the author, title, and year from the line
            getline(ss, author, ',');  // Read up to the first comma (author)
            getline(ss, title, ',');   // Read up to the second comma (title)
            getline(ss, year);         // Read the rest of the line (year)

            // Store the data in the array
            books[numberOfBooks].ISBN = numberOfBooks + 1;
            books[numberOfBooks].author = author;
            books[numberOfBooks].title = title;
            books[numberOfBooks].year = stoi(year);

            numberOfBooks++;  // Increment book count
        } else {
            cerr << "Too many books! Max capacity reached." << endl;
            break;
        }
    }

    // Close the file
    file.close();

}

int BookList:: getNumberOfBooks() const
{
    return numberOfBooks;
}

void BookList:: getBookName(string bookName)
{

}

const Book& BookList::getBookById(int id) const {
    return books[id];  // assumes id is valid
}
