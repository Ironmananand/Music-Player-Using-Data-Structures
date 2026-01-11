#include <bits/stdc++.h>
using namespace std;

struct Song {
    string name;
    Song* next;
    Song* prev;

    Song(string n) {
        name = n;
        next = prev = nullptr;
    }
};

Song* head = nullptr;
Song* tail = nullptr;
stack<string> recent;
void addSong(string name) {
    Song* newSong = new Song(name);

    if (head == nullptr) {
        head = tail = newSong;
    } else {
        tail->next = newSong;
        newSong->prev = tail;
        tail = newSong;
    }

    cout << "Added: " << name << endl;
}

void displayPlaylist() {
    if (head == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    Song* temp = head;
    cout << "\nPlaylist:\n";
    while (temp != nullptr) {
        cout << "- " << temp->name << endl;
        temp = temp->next;
    }
}

void playSong(string name) {
    Song* temp = head;

    while (temp != nullptr) {
        if (temp->name == name) {
            cout << "Now playing: " << name << endl;
            recent.push(name);
            return;
        }
        temp = temp->next;
    }
    cout << "Song not found.\n";
}

void showRecent() {
    if (recent.empty()) {
        cout << "No recently played songs.\n";
        return;
    }

    stack<string> temp = recent;
    cout << "\nRecently played:\n";
    while (!temp.empty()) {
        cout << "- " << temp.top() << endl;
        temp.pop();
    }
}

void searchSong(string name) {
    Song* temp = head;
    while (temp != nullptr) {
        if (temp->name == name) {
            cout << "Song found: " << name << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Song not found.\n";
}

void deleteSong(string name) {
    Song* temp = head;

    while (temp != nullptr) {
        if (temp->name == name) {
            if (temp == head) {
                head = head->next;
                if (head) head->prev = nullptr;
            } else if (temp == tail) {
                tail = tail->prev;
                tail->next = nullptr;
            } else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }
            delete temp;
            cout << "Deleted: " << name << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Song not found.\n";
}

void sortPlaylist() {
    if (!head || !head->next) return;

    for (Song* i = head; i != nullptr; i = i->next) {
        for (Song* j = i->next; j != nullptr; j = j->next) {
            if (i->name > j->name) {
                swap(i->name, j->name);
            }
        }
    }
    cout << "Playlist sorted alphabetically.\n";
}

void saveToFile() {
    ofstream out("playlist.txt");
    Song* temp = head;
    while (temp != nullptr) {
        out << temp->name << endl;
        temp = temp->next;
    }
    out.close();
    cout << "Playlist saved to file.\n";
}

void loadFromFile() {
    ifstream in("playlist.txt");
    string line;
    while (getline(in, line)) {
        if (!line.empty())
            addSong(line);
    }
    in.close();
    cout << "Playlist loaded from file.\n";
}
 
int main() {
    int choice;
    string song;

    while (true) {
    cout << "\n1. Add Song\n2. Show Playlist\n3. Play Song\n4. Recently Played\n5. Search Song\n6. Delete Song\n7. Sort Playlist\n8. Save Playlist\n9. Load Playlist\n10. Exit\nChoice: ";

    cin >> choice;

    if (choice == 1) {
        cout << "Enter song name: ";
        cin.ignore();
        getline(cin, song);
        addSong(song);
    }
    else if (choice == 2) {
        displayPlaylist();
    }
    else if (choice == 3) {
        cout << "Enter song to play: ";
        cin.ignore();
        getline(cin, song);
        playSong(song);
    }
    else if (choice == 4) {
        showRecent();
    }
    else if (choice == 5) {
        cout << "Enter song to search: ";
        cin.ignore();
        getline(cin, song);
        searchSong(song);
    }
    else if (choice == 6) {
        cout << "Enter song to delete: ";
        cin.ignore();
        getline(cin, song);
        deleteSong(song);
    }
    else if (choice == 7) sortPlaylist();
    else if (choice == 8) saveToFile();
    else if (choice == 9) loadFromFile();

    else {
        break;
    }
}

    return 0;
}
