# SocialNet Simulator - README

## Project Files

- **avl_tree.hpp** - Self-balancing AVL tree for storing and retrieving posts
- **graph.hpp** - Graph-based social network with user management and friendship operations
- **main.cpp** - Command-line interface for interacting with the network

## Getting Started


### Running the Program

Double click on run.bat file to run the program.

### Exiting the Program

- Type `EXIT` to quit

## Commands Reference

All commands are **CASE-SENSITIVE** and must include underscores as shown.

### 1. ADD_USER

**Syntax:** `ADD_USER <username>`

**Description:** Adds a new user to the network.

**Output:**
- Success: `ADDED USER <username> TO NETWORK.`
- If user already exists: `USER <username> ALREADY EXISTS.`

**Example:**
```
ADD_USER Alice
```
**Output:**
```
ADDED USER Alice TO NETWORK.
```

---

### 2. ADD_FRIEND

**Syntax:** `ADD_FRIEND <username1> <username2>`

**Description:** Creates a bidirectional friendship between two users.

**Output:**
- Success: `USER <username2> AND USER <username1> ARE FRIENDS.`
- If already friends: `<username1> AND <username2> ARE ALREADY FRIENDS.`
- If user1 doesn't exist: `USER <username1> DOESNOT EXIST.`
- If user2 doesn't exist: `USER <username2> DOESNOT EXIST.`

**Example:**
```
ADD_FRIEND Alice Bob
```
**Output:**
```
USER Bob AND USER Alice ARE FRIENDS.
```

---

### 3. LIST_FRIENDS

**Syntax:** `LIST_FRIENDS <username>`

**Description:** Lists all friends of a user in alphabetical order.

**Output:**
- Success header: `HERE ARE THE FRIENDS OF <username>:`
- Followed by each friend's username on a new line (sorted alphabetically)
- If user doesn't exist: `USER <username> DOESNOT EXIST.`
- If user has no friends: Only the header is printed

**Example:**
```
LIST_FRIENDS Alice
```
**Output:**
```
HERE ARE THE FRIENDS OF Alice:
bob
charlie
```

---

### 4. SUGGEST_FRIENDS

**Syntax:** `SUGGEST_FRIENDS <username> <N>`

**Description:** Suggests up to N friends based on mutual friend connections. Suggestions are ranked by the number of mutual friends (descending), then alphabetically.

**Output:**
- Success header: `FRIEND SUGGESTIONS FOR <username>:`
- Followed by each suggested username on a new line
- If N = 0: Only header is printed (no suggestions)
- If user doesn't exist or has no suggestions: Only header is printed

**Example:**
```
SUGGEST_FRIENDS Alice 3
```
**Output:**
```
FRIEND SUGGESTIONS FOR Alice:
david
emma
frank
```

**Notes:**
- Only suggests users who are NOT already friends
- Does NOT suggest the user themselves
- Suggestions are "friends of friends"

---

### 5. DEGREES_OF_SEPARATION

**Syntax:** `DEGREES_OF_SEPARATION <username1> <username2>`

**Description:** Calculates the shortest path (degrees of separation) between two users using BFS.

**Output:**
- A single integer representing the degrees of separation
- `0` if both usernames refer to the same user
- `-1` if no path exists or either user doesn't exist

**Example:**
```
DEGREES_OF_SEPARATION Alice Charlie
```
**Output:**
```
2
```

---

### 6. ADD_POST

**Syntax:** `ADD_POST <username> <content>`

**Description:** Adds a post to a user's timeline. Content can contain spaces and does NOT require quotes.

**Output:**
- Success: `ADDED POST TO <username>`
- If user doesn't exist: `USER <username> DOESNOT EXIST.`

**Example:**
```
ADD_POST Alice Hello world this is my first post
```
**Output:**
```
ADDED POST TO Alice
```

**Important Notes:**
- Post content includes everything after the username
- Content is automatically converted to lowercase
- A trailing space is added to the content
- Posts are timestamped automatically in chronological order

---

### 7. OUTPUT_POSTS

**Syntax:** `OUTPUT_POSTS <username> <N>`

**Description:** Displays the N most recent posts from a user in reverse chronological order (newest first).

**Output:**
- Success header: `HERE ARE THE MOST RECENT <N> POSTS OF <username>:`
- Followed by each post on a new line
- If N = -1: Returns ALL posts
- If user doesn't exist: Only header is printed
- If N exceeds total posts: Returns all available posts

**Example:**
```
OUTPUT_POSTS Alice 2
```
**Output:**
```
HERE ARE THE MOST RECENT 2 POSTS OF Alice:
my second post 
hello world this is my first post 
```

**Notes:**
- Posts include a trailing space
- Posts are displayed newest to oldest
- If N = -1, ALL posts are returned

---

## Error Handling

### How Errors Are Handled

| Scenario | Behavior |
|----------|----------|
| User doesn't exist | Prints error message, operation is skipped |
| User already exists | Prints message, no duplicate created |
| Friendship already exists | Prints message, no duplicate created |
| Invalid command | Prints `Unknown Command: <command>` |
| Empty input line | Silently ignored |
| N = 0 for suggestions | Returns empty list (only header printed) |
| No path between users or user doesn't exist | Returns -1 |
| Non-existent user for posts | Error message printed |

Every operation provides feedback to confirm success or explain failure.

---

### Algorithm Complexity

| Operation | Time Complexity | Space Complexity |
|---|---------|--------|
| ADD_USER | O(1) | O(1) |
| ADD_FRIEND | O(1) | O(1) |
| LIST_FRIENDS | O(F log F) | O(F) |
| SUGGEST_FRIENDS | O(F² log F) | O(F²) |
| DEGREES_OF_SEPARATION | O(V + E) | O(V) |
| ADD_POST | O(log P) | O(1) |
| OUTPUT_POSTS | O(P) | O(P) |

Where:
- F = number of friends
- V = number of users (vertices)
- E = number of friendships (edges)
- P = number of posts

---

## Complete Usage Example

### Input Commands
```
ADD_USER Alice
ADD_USER Bob
ADD_USER Charlie
ADD_USER David
ADD_FRIEND Alice Bob
ADD_FRIEND Bob Charlie
ADD_FRIEND Alice Charlie
ADD_FRIEND Charlie David
LIST_FRIENDS Bob
SUGGEST_FRIENDS Alice 2
DEGREES_OF_SEPARATION Alice David
ADD_POST Alice Hello everyone
ADD_POST Alice This is my second post
ADD_POST Bob Great day today
OUTPUT_POSTS Alice 2
OUTPUT_POSTS Alice -1
EXIT
```

### Expected Output
```
ADDED USER Alice TO NETWORK.
ADDED USER Bob TO NETWORK.
ADDED USER Charlie TO NETWORK.
ADDED USER David TO NETWORK.
USER Bob AND USER Alice ARE FRIENDS.
USER Charlie AND USER Bob ARE FRIENDS.
USER Charlie AND USER Alice ARE FRIENDS.
USER David AND USER Charlie ARE FRIENDS.
HERE ARE THE FRIENDS OF Bob:
alice
charlie
FRIEND SUGGESTIONS FOR Alice:
david
2
ADDED POST TO Alice
ADDED POST TO Alice
ADDED POST TO Bob
HERE ARE THE MOST RECENT 2 POSTS OF Alice:
this is my second post 
hello everyone 
HERE ARE THE MOST RECENT -1 POSTS OF Alice:
this is my second post 
hello everyone 
```

---
