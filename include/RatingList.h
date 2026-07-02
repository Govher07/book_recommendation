//
// Created by TmStore on 21.04.2025.
//

#ifndef RATINGLIST_H
#define RATINGLIST_H
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <cmath>
#include "../include/MemberList.h"
#include "../include/RatingList.h"
#include "../include/BookList.h"
using namespace std;
class MemberList;  // Forward declaration
class BookList;    // Forward declaration
/**
 *this class gets the ratings from a file and
 *setsratings, calculates the similarity of members, updates the rate
 *rates the book, recommends the book for the user.
 *
 */
class RatingList
{
    private:
    string* memberNames;    //array
    int** ratings;         // 2D array: [books][ratings]
    int numMembers;         // holds number of members
    int numBooks;

    public:
    RatingList();
    RatingList(int members, int books);
    ~RatingList();

    void loadRatingsFromFile(const string& fileName);
    void setRating(int memberID, int bookID, int rating);
    int getRating(int memberID, int bookID) const;
    double similarityOfMembers(int memberId1, int memberId2, const BookList& bookList) const;
    void printRatingsForMember(int memberId, const MemberList& memberList, const BookList& bookList) const;
    void recommendBooks(const MemberList& memberList, const BookList& bookList) const;
    int getNumberOfMembers() const;
    string* getMemberNames() const;  // returns pointer to names array
    void rateBook(int isbn, int rating, const BookList& bookList, MemberList& memberList);
    void updateRating(int memberId, int bookId, int newRating, const BookList& bookList);
};
#endif //RATINGLIST_H
