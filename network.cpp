#include "network.h"
#include "user.h"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>


Network::Network() {}

User* Network::getUser(int id)
{
    for (size_t i =0; i< users_.size(); i++)
    {
        if (users_[i]->getID() == id)
        {
            return users_[i];
        }
    }
    return nullptr;
}
void Network::addUser(User* user)
{
    users_.push_back(user);

}
int Network::addConnection(std::string s1, std::string s2)
{
    int id1 = getID(s1);
    int id2 = getID(s2);
    if (id1 == -1 || id2 == -1)
    {
        return -1;
    }
    User* user1 = getUser(id1);
    User* user2 = getUser(id2);
    user1->addFriend(id2);
    user2->addFriend(id1);
    return 0;
}
int Network::deleteConnection(std::string s1, std::string s2)
{
    int id1 = getID(s1);
    int id2 = getID(s2);
    if (id1 == -1 || id2 == -1)
    {
        return -1;
    }
    User* user1 = getUser(id1);
    User* user2 = getUser(id2);
    user1->deleteFriend(id2);
    user2->deleteFriend(id1);
    return 0;
}
int Network::getID(std::string name)
{
    for(size_t i=0; i<users_.size(); i++)
    {
        if (users_[i]->getName() == name)
        {
            return users_[i]->getID();
        }
    }
    return -1;
}
int Network::numUsers()
{
    return users_.size();
}

std::vector<int> Network::shortestPath(int from, int to)
{
    if (from == to) {
        return std::vector<int>{from};
    }
    User* uFrom = getUser(from);
    User* uTo = getUser(to);
    if (!uFrom || !uTo) {
        return std::vector<int>();
    }

    size_t n = users_.size();
    std::queue<int> q;
    std::vector<bool> visited(n, false);
    std::vector<int> prev(n, -1);
    visited[from] = true;
    q.push(from);

    while (q.size() > 0) {
        int cur = q.front();
        q.pop();
        User* u = getUser(cur);
        if (u) {
            for (int neighbor : u->getFriends()) {
                if (neighbor >= 0 && neighbor < n && !visited[neighbor]) {
                    prev[neighbor] = cur;
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        if (cur == to) break;
    }

    if (!visited[to]) {
        return std::vector<int>();
    }
    std::vector<int> output;
    int cur = to;
    while (cur != -1) {
        output.push_back(cur);
        cur = prev[cur];
    }
    std::reverse(output.begin(), output.end());
    return output;
}

std::vector<int> Network::distanceUser(int from, int& to, int distance)
{
    to = -1;
    if (distance < 0) {
        return std::vector<int>(); //if the distance is less than , it is incorrecct, return empty vector
    }
    if (distance == 0) {
        User* uFrom = getUser(from); //getUser(takes an int, which is the id) //returns the pointer to the user object?
        if (!uFrom) {
            return std::vector<int>(); //if the from user does not exist in the network, return empty vector
        }
        to = from;  //if the distance is 0, the to user is the same as the from user, return the from user
        return std::vector<int>{from}; // return each ID on the shortest path from "from" to "to" in a vector
    }
//  FYI shortest path is the same as relational distance
    User* uFrom = getUser(from);
    if (!uFrom) {
        return std::vector<int>();
    }

    size_t n = users_.size();
    if (from < 0 || from >= n) {
        return std::vector<int>();
    }
    std::queue<int> q;
    std::vector<bool> visited(n, false); //n = size of the network. the number of indexs of visited is the number of users in the network aka the size of the network,  false means the user has not been visited, true means the user has been visited. 
    std::vector<int> prev(n, -1); // prev is a vector where -1 means the user does not have a previous user and an int value is the id of the previous user to the current one??
    std::vector<int> dist(n, -1); // assuming this stores the distance from "from" to current user
    visited[from] = true; // starting off BFS with the id of the "from" user. this ID has been visited
    dist[from] = 0; // the value at the index "from", which is an int value, is the distance between from and from, in the future the index will be "cur", and the value stored at  index "cur" will be distance between user from and user cur, "cur" being the current id for the user being evaluated in BFS and hence the index in the dist vector where the distance will be stored
    q.push(from); //push the user's id into the queue which would be the index for the "graph" of users, instead of name of the user

    while (q.size() > 0) {
        int cur = q.front();
        q.pop();
        
        if (dist[cur] == distance) { //if the distance of cur is == to distance being looked for to becomes cur
            to = cur;
            std::vector<int> output;
            int p = cur;
            while (p != -1) { 
                output.push_back(p);
                p = prev[p]; // 
            }
            std::reverse(output.begin(), output.end());
            return output;
        }

        if (dist[cur] > distance) { 
            continue;
        } 

        User* u = getUser(cur);
        if (u) { //what is if(u) why do we need to check if the user exists again?
            for (int neighbor : u->getFriends()) { 
                if (neighbor >= 0 && neighbor < n && !visited[neighbor]) {
                    prev[neighbor] = cur;
                    visited[neighbor] = true;
                    dist[neighbor] = dist[cur] + 1;
                    q.push(neighbor);
                }
            }
        }
    }

    return std::vector<int>();
}

std::vector<int> Network::suggestFriends(int who, int& score)
{
    score = 0;
    User* userWho = getUser(who);
    if (!userWho) return std::vector<int>();

    std::set<int> friendsWho = userWho->getFriends();
    std::set<int> candidates;

    for (int f : friendsWho) {
        User* userF = getUser(f);
        if (!userF) continue;
        for (int candidate : userF->getFriends()) {
            if (candidate == who) continue;
            if (friendsWho.count(candidate)) continue;
            candidates.insert(candidate);
        }
    }

    if (candidates.empty()) return std::vector<int>();

    std::vector<int> candidateIds;
    std::vector<int> scores;
    for (int c : candidates) { //candidates is friends of friends of Who who are not Who are not already friends of Who
        int sc = 0;
        for (int f : friendsWho) { //friendsWho is friends of Who
            User* userF = getUser(f);
            if (!userF) continue;
            if (userF->getFriends().count(c)) sc++;
        }
        candidateIds.push_back(c);
        scores.push_back(sc);
    }

    int maxScore = 0;
    for (size_t i = 0; i < scores.size(); i++) {
        if (scores[i] > maxScore) maxScore = scores[i];
    }
    score = maxScore;
    std::vector<int> result;
    for (size_t i = 0; i < candidateIds.size(); i++) {
        if (scores[i] == maxScore) result.push_back(candidateIds[i]);
    }
    return result;
}

std::vector<std::vector<int> > Network::groups()
{
    size_t n = users_.size();
    std::vector<bool> visited(n, false);
    std::vector<std::vector<int> > result;

    for (size_t i = 0; i < n; i++) {
        if (users_[i] == nullptr) continue;
        int id = users_[i]->getID();
        if (id < 0 || id >= n || visited[id]) continue;

        std::vector<int> component;
        std::stack<int> st;
        st.push(id);
        while (!st.empty()) {
            int cur = st.top();
            st.pop();
            if (visited[cur]) continue;
            visited[cur] = true;
            component.push_back(cur);
            User* u = getUser(cur);
            if (!u) continue;
            for (int neighbor : u->getFriends()) {
                if (neighbor >= 0 && neighbor < n && !visited[neighbor])
                    st.push(neighbor);
            }
        }
        result.push_back(component);
    }
    return result;
}

static std::string stripLeadingTab(const std::string& s) {
    if (!s.empty() && s[0] == '\t') return s.substr(1);
    return s;
}

void Network::readUsers(const char* fname)
{
    std::ifstream file(fname);
    if (!file.is_open()) {
        std::cout << "Error opening file: " << fname << "\n";
        return;
    }

    std::string line;

   
    if (!std::getline(file, line)) {
        std::cout << "Error: empty file.\n";
        return;
    }

    int numUsers = 0;
    try {
        numUsers = std::stoi(line);
    } catch (...) {
        std::cout << "Error: first line must be the number of users.\n";
        return;
    }

    
    for (size_t i = 0; i < users_.size(); ++i) {
        if (users_[i] != nullptr) {
            delete users_[i];
            users_[i] = nullptr;
        }
    }
    users_.clear();

    users_.resize(numUsers, nullptr);

    for (int k = 0; k < numUsers; k++) {
        std::string idLine, nameLine, yearLine, zipLine, friendsLine;

        if (!std::getline(file, idLine)) { std::cout << "Error: missing id line.\n"; return; }
        if (!std::getline(file, nameLine)) { std::cout << "Error: missing name line.\n"; return; }
        if (!std::getline(file, yearLine)) { std::cout << "Error: missing year line.\n"; return; }
        if (!std::getline(file, zipLine)) { std::cout << "Error: missing zip line.\n"; return; }
        if (!std::getline(file, friendsLine)) { std::cout << "Error: missing friends line.\n"; return; }

        int id = 0, year = 0, zip = 0;

        try {
            id = std::stoi(idLine);
            year = std::stoi(stripLeadingTab(yearLine));
            zip  = std::stoi(stripLeadingTab(zipLine));
        } catch (...) {
            std::cout << "Error: bad numeric data near user block " << k << ".\n";
            return;
        }

        std::string name = stripLeadingTab(nameLine);

        
        std::string friendsText = stripLeadingTab(friendsLine);
        std::istringstream iss(friendsText);

        std::set<int> friends;
        int f;
        while (iss >> f) friends.insert(f);

       
        if (id < 0) {
            std::cout << "Error: negative user id.\n";
            return;
        }
        if (id >= (int)users_.size()) {
            users_.resize(id + 1, nullptr);
        }

        
        if (users_[id] != nullptr) delete users_[id];

        users_[id] = new User(id, name, year, zip, friends);
    }
}



void Network::writeUsers(const char* fname)
{
    std::ofstream file(fname);
    if (!file.is_open()) {
        std::cout << "Error opening file for writing" << std::endl;
        return;
    }

    for (size_t i = 0; i < users_.size(); i++) {
        User* u = users_[i];

        file << u->getID() << '\n';
        file << u->getName() << '\n';
        file << u->getYear() << '\n';
        file << u->getZip() << '\n';

        std::set<int> friends = u->getFriends();
        for (int f : friends) {
            file << f << ' ';
        }
        file << '\n';
    }

    file.close();
}