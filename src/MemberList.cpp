//
// Created by TmStore on 21.04.2025.
//
#include "../include/MemberList.h"


MemberList::MemberList() : names(nullptr), numMembers(0), active(-1) {}

MemberList::~MemberList() {
    delete[] names;
}

void MemberList::loadMembersFromRatingList(const RatingList& ratingList) {
    numMembers = ratingList.getNumberOfMembers();

    // Free old names array if already allocated
    delete[] names;

    // Allocate new memory
    names = new string[numMembers];

    // Copy names from RatingList
    string* ratingNames = ratingList.getMemberNames();
    for (int i = 0; i < numMembers; i++) {
        names[i] = ratingNames[i];
    }
}

void MemberList::addMember(string member) {
    // Check if resizing is needed
    if (numMembers >= capacity) {
        // Resize by doubling the capacity
        capacity *= 2;

        // Dynamically allocate a new array with the increased capacity
        string* temp = new string[capacity];

        // Copy old data to the new array
        for (int i = 0; i < numMembers; i++) {
            temp[i] = names[i];
        }

        // Delete the old array to prevent memory leaks
        delete[] names;

        // Point names to the new array
        names = temp;

        cout << "Resized array to new capacity: " << capacity << endl;
    }

    // Add the new member at the next available index
    names[numMembers] = member;
    numMembers++;  // Increase the number of members
    cout << "Member added. Assigned ID: " << (numMembers - 1) << endl;
}



bool MemberList::login(int id) {
    if (id >= 0 && id < numMembers) {
        active = id;
        return true;
    }
    return false;
}

void MemberList::logout() {
    active = -1;  // 0 is your "no one logged in" code
}

bool MemberList::isActive() const {
    return active >= 0;
}

int MemberList::getActiveId() const {
    return active;
}

string MemberList::getLoggedInName() const {
    if (active >= 0 && active < numMembers) {
        return names[active];
    }
    return "No member logged in.";
}

int MemberList::getMemberByID(int memberID) {
    if (memberID >= 0 && memberID < numMembers) {
        return memberID;
    }
    return -1;  // Invalid
}

string MemberList::getMemberNameById(int memberID) const {
    if (memberID >= 0 && memberID < numMembers) {
        return names[memberID];
    }
    return "Unknown Member";
}



