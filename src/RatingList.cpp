//
// Created by TmStore on 21.04.2025.
//

#include "../include/RatingList.h"
#include "../include/MemberList.h"
#include "../include/BookList.h"

RatingList::RatingList() : memberNames(nullptr), ratings(nullptr), numMembers(0), numBooks(0) {}

RatingList::RatingList(int members, int books) {
    numMembers = members;
    numBooks = books;

    ratings = new int*[numMembers];
    for (int i = 0; i < numMembers; i++) {
        ratings[i] = new int[numBooks];
        for (int j = 0; j < numBooks; j++) {
            ratings[i][j] = 0; // Default: hasn't read
        }
    }
}

RatingList::~RatingList() {
    if (ratings) {
        for (int i = 0; i < numMembers; i++) {
            delete[] ratings[i];
        }
        delete[] ratings;
    }
    delete[] memberNames;
}

void RatingList::loadRatingsFromFile(const string& fileName) {
    const int MAX_BOOKS = 100;
    const int MAX_MEMBERS = 100;

    delete[] memberNames;
    memberNames = new string[MAX_MEMBERS];   // Allocate real class memory

    ratings = new int*[MAX_MEMBERS];
    for (int i = 0; i < MAX_MEMBERS; i++) {
        ratings[i] = new int[MAX_BOOKS];
    }

    ifstream inFile(fileName);
    if(!inFile) {
        cerr << "Error opening file: " <<  fileName << endl;
        return;
    }

    string line;
    int memberCount = 0;
    int bookCount = 0;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        memberNames[memberCount] = line;

        if (getline(inFile, line)) {
            stringstream ss(line);
            int rating;
            int bookIndex = 0;

            while (ss >> rating) {
                ratings[memberCount][bookIndex++] = rating;
            }

            if (bookCount == 0) bookCount = bookIndex;  // set on first member
        }
        memberCount++;
    }

    this->numMembers = memberCount;
    this->numBooks = bookCount;

    inFile.close();
}


void RatingList::setRating(int memberID, int bookID, int rating) {
    if (memberID < numMembers && bookID < numBooks) {
        ratings[memberID][bookID] = rating;  // Update the rating
    } else {
        cout << "Invalid member or book ID!" << endl;
    }
}


int RatingList::getRating(int memberID, int bookID) const {
    if (memberID < numMembers && bookID < numBooks) {
        return ratings[memberID][bookID];
    }
    return -1;  // Invalid ID case
}

double RatingList::similarityOfMembers(int memberId1, int memberId2, const BookList& bookList) const  {
    double dotProduct = 0;
    //double norm1 = 0;
    //double norm2 = 0;

    for (int i = 0; i < bookList.getNumberOfBooks(); ++i) {
        int rating1 = ratings[memberId1][i];
        int rating2 = ratings[memberId2][i];

        dotProduct += rating1 * rating2;
       // norm1 += rating1 * rating1;
       // norm2 += rating2 * rating2;
    }

   // if (norm1 == 0 || norm2 == 0) return 0.0;  // avoid division by zero

   return dotProduct;    // Cosine similarity
}



void RatingList::recommendBooks(const MemberList& memberList, const BookList& bookList) const {
    int currentMemberId = memberList.getActiveId();  // Get the active member's ID

    int highestSimilarityId = -1;
    double highestSimilarity = -1.0;

    // Find the most similar member (other than the current member)
    for (int i = 0; i < getNumberOfMembers(); ++i) {
        if (i == currentMemberId) continue;  // Skip the current member

        // Calculate similarity between current member and other member
        double similarity = similarityOfMembers(currentMemberId, i, bookList);  // Include bookList in similarity calculation
        if (similarity > highestSimilarity) {
            highestSimilarity = similarity;
            highestSimilarityId = i;
        }
    }

    // Get the most similar member's name
    string similarMemberName = memberList.getMemberNameById(highestSimilarityId);
    cout << "You have similar taste in books as " << similarMemberName << "!" << endl;

    // Show the books the similar member liked (rating 5)
    bool foundBooks = false;
    cout << "\nHere are the books you really liked:" << endl;
    for (int i = 0; i < bookList.getNumberOfBooks(); ++i) {
        int rating = ratings[highestSimilarityId][i];  // Make sure this aligns with the book index
        if (rating == 5) {  // Only show books rated 5 (really liked)
            const Book& book = bookList.getBookById(i);  // Get the correct book by index
            cout << book.ISBN << ", " << book.author << ", " << book.title << ", " << book.year << endl;
            foundBooks = true;
        }
    }

    if (!foundBooks) {
        cout << "No books found for this member." << endl;
    }

    // Show books rated between 3 and 5
    foundBooks = false;
    cout << "\nAnd here are the books you liked:" << endl;
    for (int i = 0; i < bookList.getNumberOfBooks(); ++i) {
        int rating = ratings[highestSimilarityId][i];  // Make sure this aligns with the book index
        if (rating >= 3 && rating < 5) {  // Show books rated between 3 and 4
            const Book& book = bookList.getBookById(i);  // Get the correct book by index
            cout << book.ISBN << ", " << book.author << ", " << book.title << ", " << book.year << endl;
            foundBooks = true;
        }
    }

    if (!foundBooks) {
        cout << "No books found for this member." << endl;
    }
}


void RatingList::printRatingsForMember(int memberId, const MemberList& memberList, const BookList& bookList) const {
    // Assuming you're calling getBookById on a const reference
    string memberName = memberList.getLoggedInName();  // Or use getMemberByID if you prefer.
    cout << memberName << "'s ratings...\n";

    bool found = false;

    // Loop through the books
    for (int i = 0; i < bookList.getNumberOfBooks(); ++i) {
        int rating = ratings[memberId][i];  // assuming ratings is a 2D array [member][book]

        // This will work because getBookById is const
        const Book& book = bookList.getBookById(i);

        cout << (i + 1) << ", "
             << book.author << ", "
             << book.title << ", "
             << book.year
             << " => rating: " << rating << endl;

        found = true;
    }

    if (!found) {
        cout << "No ratings found for this member.\n";
    }
}

int RatingList::getNumberOfMembers() const
{
    return numMembers;
}

string* RatingList::getMemberNames() const {
    return memberNames;
}

void RatingList::rateBook(int isbn, int rating, const BookList& bookList, MemberList& memberList)
{
    // Find the index of the book using the ISBN
    int bookIndex = -1;
    for (int i = 0; i < bookList.getNumberOfBooks(); ++i) {
        if (bookList.getBookById(i).ISBN == isbn) {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1) {
        cout << "Book not found!" << endl;
        return;
    }

    // Find the index of the currently logged-in member
    int memberIndex = memberList.getActiveId();

    // Show current rating (if any)
    int currentRating = getRating(memberIndex, bookIndex);
    cout << "Your current rating for "
         << bookList.getBookById(bookIndex).ISBN << ", "
         << bookList.getBookById(bookIndex).author << ", "
         << bookList.getBookById(bookIndex).title << ", "
         << bookList.getBookById(bookIndex).year << " => rating: "
         << currentRating << endl;

    // Ask if the user wants to re-rate
    cout << "Would you like to re-rate this book (y/n)? ";
    char choice;
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        // Get the new rating from the user
        cout << "Enter your rating: ";
        int newRating;
        cin >> newRating;

        // Update the rating
        updateRating(memberIndex, bookIndex, newRating,bookList);

        // Display the updated rating
        cout << "Your new rating for "
             << bookList.getBookById(bookIndex).ISBN << ", "
             << bookList.getBookById(bookIndex).author << ", "
             << bookList.getBookById(bookIndex).title << ", "
             << bookList.getBookById(bookIndex).year << " => rating: "
             << newRating << endl;
    }
}

// Member function to update the rating of a book for a specific member
void RatingList::updateRating(int memberId, int bookId, int newRating, const BookList& bookList) {
    // Check if the memberId and bookId are valid
    if (memberId < 0 || memberId >= numMembers) {
        std::cerr << "Invalid member ID!" << std::endl;
        return;
    }
    if (bookId < 0 || bookId >= bookList.getNumberOfBooks()) {
        std::cerr << "Invalid book ID!" << std::endl;
        return;
    }

    // Check if the rating is valid (assuming ratings are restricted to -5, -3, 0, 1, 3, or 5)
    if (newRating != -5 && newRating != -3 && newRating != 0 && newRating != 1 && newRating != 3 && newRating != 5) {
        std::cerr << "Invalid rating value!" << std::endl;
        return;
    }

    // Update the rating for the specified member and book
    ratings[memberId][bookId] = newRating;

    // Output the new rating to confirm it was updated
    std::cout << "Your new rating for Book ID " << bookId << " is " << newRating << "." << std::endl;
}







