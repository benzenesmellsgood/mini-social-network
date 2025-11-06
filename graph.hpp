#include "avl_tree.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>
using namespace std;

class User {
    public:
    string username;
    unordered_set<string> friends; 
    AVLTree posts; 
    User(string name) : username(name) {}
};

class SocialNetwork {
public:
    unordered_map<string, User*> users;
    int postCounter; // no need for time module because we just need chrono order
    string toLower(string str) {
        string result = str;
        transform(result.begin(), result.end(), result.begin(), ::tolower);
        return result;
    }

    SocialNetwork() {postCounter = 0;}

    void addUser(string username) {
        string lowerUsername = toLower(username);
        if (users.find(lowerUsername) == users.end()) {
            users[lowerUsername] = new User(lowerUsername);
            cout << "ADDED USER " << username << " TO NETWORK.\n";
        }
        else {
            cout << "USER " << username << " ALREADY EXISTS.\n";
        }
    }

    void addFriend(string username1, string username2) {
        string lower1 = toLower(username1);
        string lower2 = toLower(username2);

        if (users.find(lower1) != users.end() && users.find(lower2) != users.end()) {
            if (users[lower1]->friends.find(lower2)!=users[lower1]->friends.end()) {cout << lower1 << " AND " << lower2 << " ARE ALREADY FRIENDS.\n"; return;}
            users[lower1]->friends.insert(lower2);
            users[lower2]->friends.insert(lower1);
            cout << "USER " << username2 << " AND " << "USER " << username1 << " ARE FRIENDS.\n";
        }
        if (users.find(lower1) == users.end()) cout << "USER " << username1 << " DOESNOT EXIST.\n";
        if (users.find(lower2) == users.end()) cout << "USER " << username2 << " DOESNOT EXIST.\n";
    }

    vector<string> listFriends(string username) {
        string lowerUsername = toLower(username);
        vector<string> friendsList;

        if (users.find(lowerUsername) != users.end()) {
            for (string friendName : users[lowerUsername]->friends) {
                friendsList.push_back(friendName);
            }
            sort(friendsList.begin(), friendsList.end());
        }
        else {
            cout << "USER " << username << " DOESNOT EXIST.\n";
        }

        return friendsList;
    }

    vector<string> suggestFriends(string username, int n) {
        string lowerUsername = toLower(username);
        if (n == 0 || users.find(lowerUsername) == users.end())  return vector<string>();

        User* user = users[lowerUsername];
        unordered_map<string, int> mutualFriendsCount;

        for (string friendName : user->friends) {
            User* friendUser = users[friendName];
            for (string fofName : friendUser->friends) {
                if (fofName == lowerUsername || user->friends.find(fofName) != user->friends.end()) continue;
                mutualFriendsCount[fofName]++;
            }
        }

        vector<pair<string, int>> candidates;
        for (auto pair : mutualFriendsCount) {
            candidates.push_back({pair.first, pair.second});
        }
        // Sort function
        sort(candidates.begin(), candidates.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first; 
        });

        vector<string> suggestions;
        int count = min(n, (int)candidates.size());
        for (int i = 0; i < count; i++) suggestions.push_back(candidates[i].first);
        return suggestions;
    }

    // BFS
    int degreesOfSeparation(string username1, string username2) {
        string lower1 = toLower(username1);
        string lower2 = toLower(username2);
        if (users.find(lower1) == users.end() || users.find(lower2) == users.end()) return -1;
        if (lower1 == lower2) return 0;
        queue<pair<string, int>> q;
        unordered_set<string> visited;

        q.push({lower1, 0});
        visited.insert(lower1);
        while (!q.empty()) {
            string currentUser = q.front().first;
            int distance = q.front().second;
            q.pop();
            for (string friendName : users[currentUser]->friends) {
                if (friendName == lower2) return distance + 1;
                if (visited.find(friendName) == visited.end()) {
                    visited.insert(friendName);
                    q.push({friendName, distance + 1});
                }
            }
        }
        return -1;
    }

    void addPost(string username, string content) {
        string lowerUsername = toLower(username);
        if (users.find(lowerUsername) != users.end()) {
            Post post(toLower(content), postCounter++);
            users[lowerUsername]->posts.insert(post);
            cout << "ADDED POST TO " << username << endl;
        }
        else cout << "USER " << username << " DOESNOT EXIST.\n";
    }

    vector<string> outputPosts(string username, int n = -1) {
        string lowerUsername = toLower(username);
        vector<string> result;
        if (users.find(lowerUsername) != users.end()) {
            vector<Post> posts = users[lowerUsername]->posts.getRecentPosts(n);
            for (Post post : posts) result.push_back(post.content);
        }
        return result;
    }
};
