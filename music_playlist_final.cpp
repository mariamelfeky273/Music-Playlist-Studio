#include <iostream>
#include <string>
using namespace std;

//⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹ DATA STRUCTURES & GLOBAL VARIABLES ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹


struct Track {
    int id;
    string title;
    string artist;
    int playCount;
};


struct playlist {
    Track data;
    playlist* next;
    playlist* prev;
};


struct treeNode {
    int id;
    Track* track;
    treeNode* left;
    treeNode* right;
    treeNode(int i, Track* t) {
        id = i;
        track = t;
        left = right = NULL;
    }
};


playlist* head = nullptr;
playlist* tail = nullptr;
playlist* currentTrack = nullptr;


treeNode* root = NULL;


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹ INPUT HELPERS⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹
// reads a number and checks that the input contains digits only returns -1 if the input is empty or invalid

int readInt() {
    string s;
    getline(cin, s);
    int len = s.length();//نقرء السطر كامل ونعرف طوله 

    if (len == 0 || len > 9)//max 9 
        return -1;

    int x = 0;
    for (int i = 0; i < len; i++) {//كل حرف string
        if (s[i] < '0' || s[i] > '9')//123
            return -1;

        x = x * 10 + (s[i] - '0');//بيتحول int
        //x=0+1 x=1
        // 10+2=12 x=12
        //120+ 3= 123
        //x=123
    }
    return x;
}

// reads a track id the id must be a positive number returns 0 if the id is invalid
int readId() {
    int id = readInt();

    if (id <= 0) {// id!=0
        cout << "Invalid ID. It must be a positive whole number." << endl;
        return 0;
    }
    return id;
}

// reads text and keeps asking until the user enters something returns false if the input ends

bool readText(string prompt, string& out) {//check text not empty
    while (true) {
        cout << prompt;

        if (!getline(cin, out)) return false;

        if (out.empty()) {
            cout << "This cannot be empty " << endl;
            continue;
        }
        return true;
    }
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹PRINT A TRACK⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹

void printTrack(const struct Track& t) {
    cout << "ྀི𓊆ID: " << t.id << "𓊇ྀི   "
         << t.title << " ᯓ " << t.artist
         << " 〢 plays: " << t.playCount << endl;
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹BINARY SEARCH TREE (BST)⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹


treeNode* getNode(int id, Track* track) {
    return new treeNode(id, track);
}


treeNode* insert(treeNode* node, Track* track) {
    if (node == NULL) {
        return getNode(track->id, track);
    }

    if (track->id < node->id) {
        node->left = insert(node->left, track);
    }
    else if (track->id > node->id) {
        node->right = insert(node->right, track);
    }

    return node;
}

Track* search(treeNode* node, int id) {
    if (node == NULL) {
        return NULL;
    }

    if (node->id == id) {
        return node->track;
    }
    if (id > node->id) {
        return search(node->right, id);
    }
    else {
        return search(node->left, id);
    }
}

// prints the tracks in ascending order of their id
void inorderTraversal(treeNode* node) {
    if (!node) return;

    inorderTraversal(node->left);
    cout << "  ";
    printTrack(*(node->track));
    inorderTraversal(node->right);
}

// displays the BST structure 
void preorderTraversal(treeNode* node, int height, string side) {
    if (!node) return;

    for (int i = 0; i < height; i++)
        cout << "    ";

    cout << side << " ";
    printTrack(*(node->track));

    preorderTraversal(node->left, height + 1, "L:");
    preorderTraversal(node->right,height + 1, "R:");
}

// finds the smallest node in the right subtree
// used when deleting a node with two children
treeNode* getReplacement(treeNode* curr) {
    curr = curr->right;

    while (curr != NULL && curr->left != NULL)
        curr = curr->left;

    return curr;
}


treeNode* deleteTreeNode(treeNode* node, int id) {
    if (node == NULL) return node;

    if (node->id > id) 
        node->left = deleteTreeNode(node->left, id);

    else if (node->id < id) 
        node->right = deleteTreeNode(node->right, id);

    else {
        // if there is no left child the right child takes its place
        if (node->left == NULL) {
            treeNode* temp = node->right;
            delete node;
            return temp;
        }

        // if there is no right child the left child takes its place
        if (node->right == NULL) {
            treeNode* temp = node->left;
            delete node;
            return temp;
        }

        // if the node has two children replace it
        treeNode* replace = getReplacement(node);
        node->id =replace->id;
        node->track = replace->track;

        // deletes the original replacment node from the right subtree
        node->right = deleteTreeNode(node->right, replace->id);
    }

    return node;
}

void freeTree(treeNode* node) {
    if (!node) return;

    freeTree(node->left);
    freeTree(node->right);
    delete node;
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹ QUEUE (PLAY NEXT)⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹
// stores track ids in the order they should be played 

const int n = 100;
int playNextQueue[n];
int front = -1, rear = -1;
bool isEmpty() {
    return (front == -1 || front > rear);
}
bool isFull() {
    return (rear == n - 1);
}
void enqueue(int trackId) {
    if (isFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear++;
    playNextQueue[rear] = trackId;

    cout << "Track ID " << trackId << " added to Play-Next queue.\n";
}
void dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return;
    }

    cout << "Playing / Removed Track ID: "
         << playNextQueue[front] << endl;

    front++;
    if (front > rear) {//empty
        front = -1;
        rear = -1;
    }
}
int peek() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return -1;
    }
    return playNextQueue[front];
}
int getRear() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return -1;
    }
    return playNextQueue[rear];//print only
}
int size() {
    if (isEmpty()) {
        return 0;
    }
    return (rear - front + 1);
}
void display() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }

    cout << "Play-Next Queue (Track IDs): ";

    for (int i = front; i <= rear; i++) {
        cout << playNextQueue[i] << " ";
    }

    cout << endl;
}
void displayQueueDetails() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }

    cout << "Play Next Queue: " << size()
         << " request(s)" << endl;

    display();
    // uses peek() and getRear() to find the first and last tracks
    Track* first = search(root, peek());
    Track* last = search(root, getRear());

    if (first != NULL)
        cout << "Next up (front): " << first->title << endl;

    if (last != NULL)
        cout << "Last request (rear): " << last->title << endl;
}

// removes a specific track id from the queue by shifting the remaining elements
void removeFromQueue(int id) {
    if (isEmpty()) return;

    int f = front; // position where the next kept id will be stored

    for (int r = front; r <= rear; r++) {
        if (playNextQueue[r] != id) {
            playNextQueue[f] = playNextQueue[r];
            f++;
        }
    }
    rear = f- 1;
    if (rear < front) {
        front = -1;
        rear = -1;
    }
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹STACK (RECENTLY PLAYED) ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹
// stores recently played track ids (LIFO)

const int stk = 10;
int history[stk];
int top = -1;

/*Checks if a track id already exists in the history
Also used when deleting a track from the history*/
void checkrepeat(int id) {
    for (int i = 0; i <= top; i++) {
        if (history[i] == id) {

            // shift the elements to fill the removed position
            for (int j = i; j < top; j++)
                history[j] = history[j + 1];

            top--;
            break;
        }
    }
}

// adds a track id to the top of the history stack
void push(int id) {
    checkrepeat(id);

    // removes the oldest track if the stack is full
    if (top >= stk - 1) {
        for (int i = 0; i < stk - 1; i++)
            history[i] = history[i + 1];

        top--;
    }

    top++;
    history[top] = id;
}

// removes and returns the most recently played track id
int pop() {
    if (top == -1)
        return -1;

    return history[top--];
}

// returns the most recent track id without removing it
int peekStack() {
    if (top == -1)
        return -1;

    return history[top];
}

// returns the number of tracks in the history
int stackSize() {
    return top + 1;
}

// checks if the history stack is empty
bool isStackEmpty() {
    return top == -1;
}

// uses the BST to find and display a track using its id
void printHistoryTrack(int id) {
    Track* t = search(root, id);

    if (t != NULL)
        printTrack(*t);
    else
        cout << "(track " << id << " no longer exists)" << endl;
}

// displays the history without removing its elements
void displayHistory() {
    if (isStackEmpty()) {
        cout << "u haven't listened to any songs \n";
        return;
    }

    cout << "Recently played: " << stackSize()
         << " of " << stk << " song(s), newest first" << endl;

    // starts from the top to display the newest track first
    for (int i = top; i >= 0; i--) {
        cout << "  " << (top - i + 1) << ". ";
        printHistoryTrack(history[i]);
    }
}

// display the history and clear all its elements using pop()
void popSongs() {
    if (isStackEmpty()) {
        cout << "u haven't listened to any songs \n";
        return;
    }

    cout << "your recent songs (newest first): \n";

    int rank = 1;

    while (!isStackEmpty()) {
        int id = pop();
        cout << "  " << rank++ << ". ";
        printHistoryTrack(id);
    }

    cout << "History cleared " << endl;
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹LINKED LIST (PLAYLIST) ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹
// stores the actual track information and maintains playlist order

bool playlistEmpty() {
    return head == nullptr;
}

int playlistSize() {
    int count = 0;
    struct playlist* curr = head;

    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }

    return count;
}

void insertAtStart(struct Track d) {
    struct playlist* newNode = new playlist;

    newNode->data = d;
    newNode->prev = nullptr;
    newNode->next = head;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        currentTrack = newNode;
    }
    else {
        head->prev = newNode;
        head = newNode;
    }
}
void insertAtEnd(struct Track d) {
    struct playlist* newNode = new playlist;

    newNode->data = d;
    newNode->prev = nullptr;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        currentTrack = newNode;
    }
    else {
        // connects the new node to the previous last node
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void insertAtMiddle(struct Track d, int position) {
    int size = playlistSize();

    if (position <= 1 || head == nullptr) {
        insertAtStart(d);
        return;
    }
    else if (position > size) {
        insertAtEnd(d);
        return;
    }

    struct playlist* temp = head;

    // moves to the node before the required position
    for (int i = 1; i < position - 1 && temp->next != nullptr; i++) {
        temp = temp->next;
    }

    struct playlist* newNode = new playlist;
    newNode->data = d;
    newNode->prev = temp;
    newNode->next = temp->next;

    // updates the surrounding node pointers
    if (temp->next != nullptr) {
        temp->next->prev = newNode;
    }

    temp->next = newNode;
}
void moveCurrentIfDeleted(struct playlist* target) {
    if (currentTrack == target) {

        // moves to the next track if possible
        if (target->next != nullptr) {
            currentTrack = target->next;
        }
        // moves to the previous track
        else if (target->prev != nullptr) {
            currentTrack = target->prev;
        }
        else {
            currentTrack = nullptr;
        }
    }
}

bool deleteFromStart(struct Track& removedData) {
    if (head == nullptr) {
        return false;
    }
    struct playlist* temp = head;
    removedData = temp->data;
    moveCurrentIfDeleted(temp);
    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    }
    else {
        head = head->next;
        head->prev = nullptr;
    }

    delete temp;
    return true;
}
bool deleteFromEnd(struct Track& removedData) {
    if (tail == nullptr) {
        return false;
    }

    struct playlist* temp = tail;
    removedData = temp->data;

    moveCurrentIfDeleted(temp);

    if (head == tail) {
        head = nullptr;
        tail = nullptr;
    }
    else {
        tail = tail->prev;
        tail->next = nullptr;
    }

    delete temp;
    return true;
}
bool deleteFromMiddle(int position, struct Track& removedData) {
    int size = playlistSize();

    if (head == nullptr || position < 1 || position > size) {
        return false;
    }
    if (position == 1) {
        return deleteFromStart(removedData);
    }
    if (position == size) {
        return deleteFromEnd(removedData);
    }
    struct playlist* curr = head;

    for (int i = 1; i < position && curr != nullptr; i++) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    removedData = curr->data;
    moveCurrentIfDeleted(curr);

    // connects the previous and next nodes to each other
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;

    delete curr;
    return true;
}

void printPlaylistForward() {
    if (playlistEmpty()) {
        cout << "playlist is empty." << endl;
        return;
    }

    cout << "Playlist Forward (Total Songs: "
         << playlistSize() << ")\n" << endl;

    struct playlist* curr = head;
    int ID = 1;

    while (curr != nullptr) {
        cout << ID++ << "⋆";

        if (curr == currentTrack) {
            cout << " ꒰CURRENT꒱  ";
        }

        printTrack(curr->data);
        curr = curr->next;
    }
}

void printPlaylistBackward() {
    if (playlistEmpty()) {
        cout << "playlist is empty." << endl;
        return;
    }

    cout << "Playlist Backward (Total Songs: "
         << playlistSize() << ")\n" << endl;

    struct playlist* curr = tail;
    int ID = playlistSize();

    while (curr != nullptr) {
        cout << ID-- << "⋆";

        if (curr == currentTrack) {
            cout << " ꒰CURRENT꒱  ";
        }

        printTrack(curr->data);
        curr = curr->prev;
    }
}
void searchByArtist(const string& findArtist) {
    if (playlistEmpty()) {
        cout << "playlist is empty." << endl;
        return;
    }

    bool found = false;
    struct playlist* curr = head;

    cout << "Search Results For Artist (" << findArtist << "):\n" << endl;

    while (curr != nullptr) {
        if (curr->data.artist == findArtist) {
            printTrack(curr->data);
            found = true;
        }

        curr = curr->next;
    }

    if (!found) {
        cout << "No tracks found found for (" << findArtist << ")." << endl;
    }
}

/* finds the linked list node that contains a specific track id
returns null if the track does not exist*/ 
struct playlist* nodeById(int id) {
    struct playlist* curr = head;

    while (curr != nullptr) {
        if (curr->data.id == id)
            return curr;

        curr = curr->next;
    }

    return nullptr;
}

/*finds the position of a track using its id
 returns 0 if the track does not exist*/
int positionOfId(int id) {
    int pos = 1;
    struct playlist* curr = head;

    while (curr != nullptr) {
        if (curr->data.id == id)
            return pos;

        curr = curr->next;
        pos++;
    }

    return 0;
}

// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹MENU ACTIONS ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹

// Inserts a track into the linked list and BST
void addTrack() {
    cout << "Enter track ID: ";
    int id = readId();
    if (id == 0) return;

    // checks the bst to avoid duplicate ids
    if (search(root, id) != NULL) {
        cout << "Duplicate ID: track " << id
             << " already exists. Nothing was added." << endl;
        return;
    }

    Track t;                                                                                                                                    
    t.id = id;
    t.playCount = 0;

    if (!readText("Enter title: ", t.title)) return;
    if (!readText("Enter artist: ", t.artist)) return;

    cout << "Add at: 1) the start  2) the end  3) a position: ";
    int where = readInt();

    if (where == 1) {
        insertAtStart(t);
    }
    else if (where == 2) {
        insertAtEnd(t);
    }
    else if (where == 3) {
        cout << "Position (1 to " << playlistSize() + 1 << "): ";
        int pos = readInt();

        if (pos < 1 || pos > playlistSize() + 1) {
            cout << "Invalid position. Nothing was added." << endl;
            return;
        }

        insertAtMiddle(t, pos);
    }
    else {
        cout << "Invalid choice. Nothing was added." << endl;
        return;
    }

    // gets the track from the linked list and adds its address to the BST
    root = insert(root, &(nodeById(id)->data));

    cout << "Track added." << endl;
}

void removeTrack() {
    if (playlistEmpty()) {
        cout << "Playlist is empty. Nothing to remove." << endl;
        return;
    }

    cout << "Enter ID of the track to remove: ";
    int id = readId();
    if (id == 0) return;

    if (search(root, id) == NULL) {
        cout << "Track not found: no track has ID " << id << "." << endl;
        return;
    }

    int pos = positionOfId(id);

    root = deleteTreeNode(root, id);

    Track removed;

    deleteFromMiddle(pos, removed);
 
    removeFromQueue(id);

    // removes the track id from stack
    checkrepeat(id);

    cout << "Track \"" << removed.title
         << "\" removed from the playlist, the BST, the queue and the history."
         << endl;
}

void updateTrack() {
    if (playlistEmpty()) {
        cout << "Playlist is empty. Nothing to update." << endl;
        return;
    }

    cout << "Enter ID of the track to update: ";
    int id = readId();
    if (id == 0) return;

    // finds track by BST
    Track* t = search(root, id);

    if (t == NULL) {
        cout << "Track not found: no track has ID " << id << "." << endl;
        return;
    }

    cout << "Current: ";
    printTrack(*t);

    string newTitle, newArtist;

    if (!readText("Enter new title: ", newTitle)) return;
    if (!readText("Enter new artist: ", newArtist)) return;

    // updates the track info 
    t->title = newTitle;
    t->artist = newArtist;

    cout << "Track updated." << endl;
}

void searchById() {
    cout << "Enter ID to search for: ";
    int id = readId();
    if (id == 0) return;

    Track* t = search(root, id);

    if (t != NULL) {
        cout << "Found: ";
        printTrack(*t);
    }
    else {
        cout << "Track not found: no track has ID " << id << "." << endl;
    }
}
 
void searchArtistMenu() {
    string artist;

    if (!readText("Enter artist to search for: ", artist)) return;

    searchByArtist(artist);
}

void playTrack(struct playlist* node) {
    currentTrack = node;
    node->data.playCount++;

    push(node->data.id);

    cout << "Now playing: ";
    printTrack(node->data);
}


void playCurrent() {
    if (currentTrack == nullptr) {
        cout << "Playlist is empty." << endl;
        return;
    }

    playTrack(currentTrack);
}

void playNext() {
    if (!isEmpty()) {
        int id = peek();  

        dequeue(); 

        // uses the BST to check that the track exists
        Track* t = search(root, id);

        if (t != NULL) {
            cout << "(from the play next queue) ";
            playTrack(nodeById(id));
            return;
        }
    }

    if (currentTrack == nullptr) {
        cout << "Playlist is empty." << endl;
    }
    else if (currentTrack->next != nullptr) {
        playTrack(currentTrack->next);
    }
    else {
        cout << "End of the playlist. There is no next track." << endl;
    }
}

void playPrevious() {
    if (currentTrack == nullptr) {
        cout << "Playlist is empty." << endl;
    }
    else if (currentTrack->prev == nullptr) {
        cout << "Already at the first track." << endl;
    }
    else {
        playTrack(currentTrack->prev);
    }
}

/* removes the latest song from the stack
  and returns to the previous one*/
void historyBack() {
    if (stackSize() < 2) {
        cout << "No earlier song in the history to go back to." << endl;
        return;
    }

    int justPlayed = pop(); // removes the most recent song

    // previous song is now at the top 
    int previousId = peekStack();

    // finds the previous song in the linked list
    struct playlist* node = nodeById(previousId);

    if (node == nullptr) {
        cout << "That track no longer exists." << endl;
        return;
    }

    cout << "(back from track " << justPlayed << ") ";

    // plays the previous song and updates the history
    playTrack(node);
}

void queueTrack() {
    if (playlistEmpty()) {
        cout << "Playlist is empty. Add tracks first." << endl;
        return;
    }

    cout << "Enter ID of the track to play next: ";
    int id = readId();
    if (id == 0) return;
 
    if (search(root, id) == NULL) {
        cout << "Track not found: no track has ID " << id << "." << endl;
        return;
    }

    enqueue(id);
}

void cleanup() {
    struct playlist* curr = head;

    while (curr != nullptr) {
        struct playlist* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }

    head = tail = currentTrack = nullptr;

    freeTree(root);
    root = NULL;
}


// ⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹ MAIN⊹₊ ˚‧︵‿₊୨ ᰔ ୧₊‿︵‧ ˚ ₊⊹
 
int main() {
    int choice;

    do {
        cout << "\nִ་༘࿐𝄞𝄢℘ 𝓜𝓾𝓼𝓲𝓬 𝓟𝓵𝓪𝔂𝓵𝓲𝓼𝓽 𝓢𝓽𝓾𝓭𝓲𝓸 ִ་༘࿐𝄞𝄢℘" << endl;
        cout << " 1⋆ Add a track" << endl;
        cout << " 2⋆ Remove a track (by ID)" << endl;
        cout << " 3⋆ Update a track" << endl;
        cout << " 4⋆ Search a track by ID (BST)" << endl;
        cout << " 5⋆ Search tracks by artist (linear search)" << endl;
        cout << " 6⋆ Display playlist (first to last)" << endl;
        cout << " 7⋆ Display playlist (last to first)" << endl;
        cout << " 8⋆ Show tracks sorted by ID (BST inorder)" << endl;
        cout << " 9⋆ Show BST shape (BST preorder)" << endl;
        cout << "10⋆ Play the current track" << endl;
        cout << "11⋆ Next track (play next queue first)" << endl;
        cout << "12⋆ Previous track" << endl;
        cout << "13⋆ Add a track to the play next queue" << endl;
        cout << "14⋆ Show the play next queue" << endl;
        cout << "15⋆ Show recently played (history)" << endl;
        cout << "16⋆ Back to the previously played song (history pop)" << endl;
        cout << "17⋆ Show recently played AND clear it" << endl;
        cout << "18⋆ Exit" << endl;

        cout << "Enter your choice: ";
        choice = readInt();

        cout << endl;

        // stops the program if the input stream ends
        if (cin.eof())
            break;

        if (choice == -1) {
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1:  addTrack();              break;
            case 2:  removeTrack();           break;
            case 3:  updateTrack();           break;
            case 4:  searchById();            break;
            case 5:  searchArtistMenu();      break;
            case 6:  printPlaylistForward();  break;
            case 7:  printPlaylistBackward(); break;

            case 8:
                if (root == NULL)
                    cout << "No tracks." << endl;
                else {
                    cout << endl << "(in order)Tracks sorted by ID:" << endl;
                    inorderTraversal(root);
                }
                break;

            case 9:
                if (root == NULL)
                    cout << "No tracks." << endl;
                else {
                    cout << "(preorder)BST shape: " << endl;
                    preorderTraversal(root, 0, "root");
                    cout << endl;
                }
                break;

            case 10: playCurrent();           break;
            case 11: playNext();              break;
            case 12: playPrevious();          break;
            case 13: queueTrack();            break;
            case 14: displayQueueDetails();   break;
            case 15: displayHistory();        break;
            case 16: historyBack();           break;
            case 17: popSongs();              break;

            case 18:
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid Choice. Please pick a number from 1 to 18."
                     << endl;
        }

    } while (choice != 18);

    // frees the allocated memory before closing  
    cleanup();

    cout << " Goodbye! ˙𐃷˙" << endl;

    return 0;
}