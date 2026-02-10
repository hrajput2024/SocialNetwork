//user.h
#include <set>
#include <string>
#ifndef USER_H
#define USER_H

class User {
    public:
        // PRE: valid args
        // POST: constructs a User
        User (int id, std::string name, int year, int zip, std::set<int> friends);

        // PRE: object exists
        // POST: returns id
        int getID();

        // PRE: object exists
        // POST: returns name
        std::string getName();

        // PRE: object exists
        // POST: returns year
        int getYear();

        // PRE: object exists
        // POST: returns zip
        int getZip();

        // PRE: object exists
        // POST: returns friends set
        std::set<int> getFriends();

        // PRE: object exists
        // POST: adds id to friends (if not present)
        void addFriend(int id);

        // PRE: object exists
        // POST: removes id from friends (if present)
        void deleteFriend(int id);
    private:
        int id_;
        std::string name_;
        int year_;
        int zip_;
        std::set<int> friends_;
};

#endif