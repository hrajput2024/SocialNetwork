#include <vector>
#include "user.h"
#ifndef NETWORK_H
#define NETWORK_H

class Post;

class Network {
    public:
        std::vector<User*> users_;
        Network();
        // PRE: none
        // POST: constructs Network
        
        // PRE: valid id
        // POST: returns User* or nullptr
        User * getUser(int id);

        // PRE: `user` valid
        // POST: adds user to list
        void addUser(User*);

        // PRE: names valid
        // POST: adds connection, 0 on success, -1 on error
        int addConnection(std::string s1, std::string s2);

        // PRE: names valid
        // POST: deletes connection, 0 on success, -1 on error
        int deleteConnection(std::string s1, std::string s2);

        // PRE: name valid
        // POST: returns id or -1
        int getID(std::string name);

        // PRE: none
        // POST: returns number of users
        int numUsers();

        // PRE: `fname` points to a readable file
        // POST: loads users from file (replaces existing list)
        void readUsers(const char* fname);

        // PRE: `fname` points to a writable path
        // POST: writes users to file
        void writeUsers(const char* fname);

        // PRE: valid ids
        // POST: returns shortest path as vector (empty if none)
        std::vector<int> shortestPath(int from, int to);

        // PRE: from valid
        // POST: finds a user at given distance; returns path or empty
        std::vector<int> distanceUser(int from, int& to, int distance);

        // PRE: who valid
        // POST: returns friend suggestions and sets score
        std::vector<int> suggestFriends(int who, int& score);

        // PRE: none
        // POST: returns connected components
        std::vector<std::vector<int> > groups();

        // PRE: fname points to a readable file
        // POST: loads posts from file, returns 0 on success, -1 on error
        int readPosts(char* fname);

        // PRE: fname points to a writable path
        // POST: writes posts to file, returns 0 on success, -1 on error
        int writePosts(char* fname);

        // PRE: post is valid
        // POST: assigns messageId and appends post to profile's list
        void addPost(Post* post);

        // PRE: id valid
        // POST: returns posts for given profile id
        std::vector<Post*> getPosts(int id);

        // PRE: post valid
        // POST: returns display string for post
        std::string postDisplayString(Post* post);

        // PRE: profileId valid
        // POST: returns most recent posts as a string
        std::string getPostsString(int profileId, int howMany);

    private:
        std::vector<std::vector<Post*> > posts_;

};
#endif
