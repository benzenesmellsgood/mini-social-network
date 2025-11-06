#include <iostream>
#include <sstream>
#include <string>
#include "graph.hpp"

using namespace std;

int main() {
    SocialNetwork network;
    string line;
    
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string command;
        iss >> command;
        if (command == "ADD_USER") {
            string username;
            iss >> username;
            network.addUser(username);
        }
        else if (command == "ADD_FRIEND") {
            string username1, username2;
            iss >> username1 >> username2;
            network.addFriend(username1, username2);
        }
        else if (command == "LIST_FRIENDS") {
            string username;
            iss >> username;
            vector<string> friends = network.listFriends(username);
            cout << "HERE ARE THE FRIENDS OF " << username << ":" << endl;
            for (string friendName : friends) {
                cout << friendName << endl;
            }
        }
        else if (command == "SUGGEST_FRIENDS") {
            string username;
            int n;
            iss >> username >> n;
            vector<string> suggestions = network.suggestFriends(username, n);
            cout << "FRIEND SUGGESTIONS FOR " << username << ":" << endl;
            for (string suggestion : suggestions) {
                cout << suggestion << endl;
            }
        }
        else if (command == "DEGREES_OF_SEPARATION") {
            string username1, username2;
            iss >> username1 >> username2;
            int degrees = network.degreesOfSeparation(username1, username2);
            cout << degrees << endl;
        }
        else if (command == "ADD_POST") {
            string username;
            iss >> username;
            string content,x;
            while (iss >> x)  content+=x +' '; 
            network.addPost(username, content);
        }
        else if (command == "OUTPUT_POSTS") {
            string username;
            int n;
            iss >> username >> n;
            vector<string> posts = network.outputPosts(username, n);
            cout << "HERE ARE THE MOST RECENT " << n << " POSTS OF " << username << ":" << endl;
            for (string post : posts) {
                cout << post << endl;
            }
        }
        else if (command == "EXIT") return 0;
        else cout << "Unknown Command: " << command << endl;
    }

    return 0;
}
