#include "network.h"
#include "user.h"
#include<iostream>
#include<string>


void printMenu() {
    std::cout << "1. Add a user\n";
    std::cout << "2. Add friend connection\n";
    std::cout << "3. Delete friend connection\n";
    std::cout << "4. Write to file\n";
    std::cout << "5. View most recent posts for a user\n";
    std::cout << "Enter an option number (any other number exits to exit):\n";
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: " << argv[0] << " users.txt posts.txt\n";
        return 1;
    }

    Network net;
    net.readUsers(argv[1]);
    if (net.readPosts(argv[2]) == -1) {
        std::cout << "Error: could not open posts file.\n";
        return 1;
    }

    while (true) {
        printMenu();

        int option;
        if (!(std::cin >> option)) {
            return 0;
        }

        if (option == 1) {
            
            std::cout << "Enter first name, last name, birth year, zip code:\n";

            std::string first, last;
            int year, zip;
            
            if (!(std::cin >> first >> last >> year >> zip)) {
                std::cout << "Error: invalid input for option 1.\n";
                return 0;
            }

            std::string name = first + " " + last;

            
            int newId = net.numUsers() + 1;

            std::set<int> emptyFriends;
            User* u = new User(newId, name, year, zip, emptyFriends);
            net.addUser(u);

            std::cout << "Added user " << name << " with id " << newId << ".\n";
        }
        else if (option == 2) {

            std::cout << "Enter in this format without brackets: [User 1 Fist name] [User 1 Last Name] [User 2 First Name] [User 2 Last Name]\n";
            
            std::string f1, l1, f2, l2;
            if (!(std::cin >> f1 >> l1 >> f2 >> l2)) {
                std::cout << "Error: invalid input for option 2.\n";
                return 0;
            }

            std::string name1 = f1 + " " + l1;
            std::string name2 = f2 + " " + l2;

            int res = net.addConnection(name1, name2);
            if (res == -1) {
                std::cout << "Error: one or both users do not exist.\n";
                continue;
            }

            std::cout << "Connected " << name1 << " and " << name2 << ".\n";
        }
        else if (option == 3) {
            std::cout << "Enter in this format without brackets: [User 1 Fist name] [User 1 Last Name] [User 2 First Name] [User 2 Last Name]\n";
            std::string f1, l1, f2, l2;
            if (!(std::cin >> f1 >> l1 >> f2 >> l2)) {
                std::cout << "Error: invalid input for option 3.\n";
                return 0; 
            }

            std::string name1 = f1 + " " + l1;
            std::string name2 = f2 + " " + l2;

            int res= net.deleteConnection(name1, name2);
            if (res == -1) {
                std::cout << "Error: one or both users do not exist or are not friends.\n";
                continue;
            }
            std::cout << "Deleted connection between " << name1 << " and " << name2 << ".\n";
        }
        else if (option == 4) {
            
            std::string outname;
            if (!(std::cin >> outname)) {
                std::cout << "Error: invalid input for option 4.\n";
                return 0; 
            }

            int before = net.numUsers();
            net.writeUsers(outname.c_str());

            
            
            
            std::cout << "Wrote " << before << " users to " << outname << ".\n";
        }
        else if (option == 5) {
            std::cout << "Enter first name, last name, number of posts:\n";
            std::string first, last;
            int howMany = 0;
            if (!(std::cin >> first >> last >> howMany)) {
                std::cout << "Error: invalid input for option 5.\n";
                return 0;
            }

            std::string name = first + " " + last;
            int id = net.getID(name);
            if (id == -1) {
                std::cout << "Error: user not found.\n";
                continue;
            }

            std::string posts = net.getPostsString(id, howMany);
            if (!posts.empty()) {
                std::cout << posts << "\n";
            }
        }
        else {
            
            return 0;
        }
    }
}
