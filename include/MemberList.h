//
// Created by TmStore on 21.04.2025.
//

#ifndef MEMBERLIST_H
#define MEMBERLIST_H

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "../include/RatingList.h"
#include "../include/BookList.h"
using namespace std;
class RatingList;

/**
 *This class gets the member names and count from RatingList class
 *adds member
 *logs in a member
 *logs out a member
 *checks if the member is active
 *
 */
class MemberList
{
private:
    string* names;                 //array to hold the member names
    int numMembers;                //to count the number of members
    int capacity;                  //Max capacity before resizing
    int active;                   //set to 0 if no one is logged in

    public:
    MemberList();                          //constructor
    ~MemberList();                        //Destructor

    void loadMembersFromRatingList(const RatingList& ratingList);
    void addMember(string member);                                        //add a new member
    bool login(int id);                                                   //let the member to login
    void logout();                                                        //logout function
    bool isActive() const;                                                 //Checks if the member active
    int getActiveId() const;                                               //gets the active id if -1 means not active
    string getLoggedInName() const;                                        //get the name of logged in member
    int getMemberByID(int memberID);                                       //gets each member's id
    string getMemberNameById(int memberID) const;                          //gets name of member by their Id
};

#endif //MEMBERLIST_H
