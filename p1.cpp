#include "include/BookList.h"
#include "include/MemberList.h"
#include "include/RatingList.h"
#include <iostream>
#include <string>
using namespace std;


/**
 * the main class which implements all the functions from headers
 * creates the UI and completes the requests from the user
 * @return 0 to indicate successful implementation
 */

int main() {

    cout << "Welcome to Book Recomendation Program!" << endl;
    BookList bookList;
    MemberList memberList;
    RatingList ratingList;
    string bookFile, ratingFile;

    cout << "\nEnter books file: ";
    cin >> bookFile;
    cout << "Enter rating file: ";
    cin >> ratingFile;

    // Load Ratings FIRST
    ratingList.loadRatingsFromFile(ratingFile);

    // Now that ratingList knows how many members exist, sync memberList
    memberList.loadMembersFromRatingList(ratingList);
    cout << "# of members: " << ratingList.getNumberOfMembers() << endl;

    // Load books
    bookList.loadBooks(bookFile);
    cout << "# of books: " << bookList.getNumberOfBooks() << endl;

    int choice;
    bool running = true;

    while (running) {
        if (!memberList.isActive()) {
            cout << "\n************** MENU **************" << endl;
            cout << "* 1. Add a new member            *" << endl;
            cout << "* 2. Add a new book              *" << endl;
            cout << "* 3. Login                       *" << endl;
            cout << "* 4. Quit                        *" << endl;
            cout << "**********************************" << endl;
            cout << "\nEnter a menu option: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string name;
                    cout << "Enter member name: ";
                    cin.ignore();
                    getline(cin, name);
                    memberList.addMember(name);
                    break;
                }
                case 2: {
                    string author, title;
                    int year;
                    cout << "Enter author: ";
                    cin.ignore();
                    getline(cin, author);
                    cout << "Enter title: ";
                    getline(cin, title);
                    cout << "Enter year: ";
                    cin >> year;
                    bookList.addBook(author, title, year);
                    break;
                }
                case 3: {
                    int id;
                    cout << "Enter member account (1-" << ratingList.getNumberOfMembers() << "): ";
                    cin >> id;
                    id--;  // Convert to 0-based indexing for internal logic
                    if (memberList.login(id)) {
                        cout << memberList.getLoggedInName() << ", you are logged in!\n";
                    } else {
                        cout << "Login failed. Invalid account.\n";
                    }
                    break;
                }
                case 4:
                    running = false;
                    break;
                default:
                    cout << "Invalid option.\n";
            }
        } else {
            cout << "\n************** MENU **************" << endl;
            cout << "* 1. Add a new member            *" << endl;
            cout << "* 2. Add a new book              *" << endl;
            cout << "* 3. Rate book                   *" << endl;
            cout << "* 4. View ratings                *" << endl;
            cout << "* 5. See recommendations         *" << endl;
            cout << "* 6. Logout                      *" << endl;
            cout << "**********************************" << endl;
            cout << "\nEnter a menu option: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    string name;
                    cout << "Enter member name: ";
                    cin.ignore();
                    getline(cin, name);
                    memberList.addMember(name);
                    break;
                }
                case 2: {
                    string author, title;
                    int year;
                    cout << "Enter author: ";
                    cin.ignore();
                    getline(cin, author);
                    cout << "Enter title: ";
                    getline(cin, title);
                    cout << "Enter year: ";
                    cin >> year;
                    bookList.addBook(author, title, year);
                    break;
                }
            case 3: {
                        int bookID, rating;

                        // Get the book ISBN and validate it
                        cout << "Enter the ISBN for the book you'd like to rate: ";
                        cin >> bookID;

                        if (bookID < 1 || bookID > bookList.getNumberOfBooks()) {
                            cout << "Invalid ISBN!" << endl;
                            break;
                        }

                        bookID--;  // Adjust to zero-based index for internal logic

                        // Display the current rating for the book
                        int currentRating = ratingList.getRating(memberList.getActiveId(), bookID);
                        cout << "Your current rating for " << bookID + 1 << ", "
                             << bookList.getBookById(bookID).author << ", "
                             << bookList.getBookById(bookID).title << ", "
                             << bookList.getBookById(bookID).year << " => rating: "
                             << currentRating << endl;

                        // Ask the user if they want to re-rate the book
                        char choice;
                        cout << "Would you like to re-rate this book (y/n)? ";
                        cin >> choice;

                        if (choice == 'y' || choice == 'Y') {
                            cout << "Enter your rating: ";
                            cin >> rating;

                            // Update the rating
                            ratingList.setRating(memberList.getActiveId(), bookID, rating);

                            // Display the new rating
                            cout << "Your new rating for " << bookID + 1 << ", "
                                 << bookList.getBookById(bookID).author << ", "
                                 << bookList.getBookById(bookID).title << ", "
                                 << bookList.getBookById(bookID).year << " => rating: "
                                 << rating << endl;
                        } else {
                            cout << "Rating not changed." << endl;
                        }
                        break;
            }

                case 4:
                    ratingList.printRatingsForMember(memberList.getActiveId(), memberList, bookList);

                    break;
                case 5:
                    ratingList.recommendBooks(memberList, bookList);

                    break;
                case 6:
                    memberList.logout();
                    cout << "Logged out.\n";
                    break;
                default:
                    cout << "Invalid option.\n";
            }
        }
    }

    return 0;
}
