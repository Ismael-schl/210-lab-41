//COMSC 210 | Lab 41 | Ismael Hadi
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int gen_hash_index(string str);

struct song {
        string name;
        int minutes;
        int seconds;
};

map<int, song> populatesongs();

//main_menu based on my binary tree manager
int main_menu() {
    int choice = 0;
    //Engine loop
    while (true) {
        cout << "*** HadiStream: C++ Song Manager! ***" << endl;
        cout << "[1] Display song database" << endl << "[2] Create a new playlist" << endl <<  "[3] Display current playlists" << endl << "[4] Display last listened" << endl << "[5] Listen to a song" << endl << "[6] Exit" << endl;
        cout << "Choice --> ";
        cin >> choice;
        if (choice == 1 || choice == 2 || choice == 3 || choice == 4 || choice == 5 || choice == 6) {
            return choice;
        }
        else {
            cout << "Choice must be an integer between 1 and 6, try again" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
};

int main() {
    srand(time(0));
    map<int, song> songs;
    songs = populatesongs();
    
    //vector to hold playlists
    vector<vector <int>> playlists;

    //queue to hold 10 random songs initially and go from there
    queue<int> listenq;

    //main menu functionality in main
    int choice = 0;
    while (choice !=6) {
        choice = main_menu();
        switch (choice) {
            case 1: {
                cout << "Data base is as shown below: " << endl;
                for (auto entry : songs) {
                    cout << "ID: " << entry.first << "   Name: " << entry.second.name << "    Length: " << entry.second.minutes << " minutes and " << entry.second.seconds << " second(s)" << endl;
                }
                break;
            }
            case 2: {
                vector<int> playlist; 
                int more = 1;
                while (more == 1) {
                    cout <<"Enter the ID of the first song you would like to add to this playlist:" << endl;
                    int ID = 0;
                    cin >> ID;
                    if (songs.count(ID) == 0) {
                        cout << "No song in the database has that ID, try again." << endl;
                        cin.clear();
                        cin.ignore(100000, '\n');
                        continue;
                    }
                    playlist.push_back(ID);
                    cout << "Song " << songs[ID].name << " entered into playlist " << endl << "Enter 1 to add another or enter 0 to exit playlist maker." << endl;
                    while (!(cin>>more) || (more !=0 && more != 1)) {
                        cout << "Please enter 1 or 0." << endl;
                        cin.clear();
                        cin.ignore(100000, '\n');
                    }
                }
                if (!playlist.empty()) {
                        playlists.push_back(playlist);
                    }
                break;
            }
            case 3: {
                if (!playlists.empty()) {
                    for (int i = 0; i < playlists.size(); i++) {
                        cout << "Playlist " << i+1 << ":" << endl;
                        for (int id : playlists[i]) {
                            cout << " " << songs[id].name << endl;
                        }
                        cout << endl;
                    }
                }
                else {
                    cout << "No current playlists to display!\n";
                }
                break;
            }
            case 4: {
                cout << "Coming soon!\n";
                break;
            }
            case 5: {
                cout << "Now playing: ";
                if (listenq.empty()) {
                    vector<int> ids;
                    for (auto entry : songs) {
                        ids.push_back(entry.first);
                    }
                    for (int i = 0; i < 10; i++) {
                        int pick = rand() % ids.size();
                        listenq.push(ids[pick]);
                        ids.erase(ids.begin() + pick);
                    }
                }
                int curr = listenq.front();
                listenq.pop();
                cout << songs[curr].name << endl;
                cout << "Songs left in queue: " << listenq.size() << endl;
                cout << "To add another song to the queue, press 1. Otherwise, enter 0.\n";
                int add = 0;
                cin >> add;
                if (add == 1) {
                    int id = 0;
                    cout << "Song ID: ";
                    cin >> id;
                    if (songs.count(id) == 0) {
                        cout << "No song with that ID." << endl;
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    else {
                        listenq.push(id);
                        cout << "Added " << songs[id].name << endl;
                    }
                }
                break;
            }
            case 6: 
                cout << "Goodbye!";
                break;
            default: {
                cout << "Must be an integer between 1-6" << endl;
                break;
            }
        }
    }

    return 0;
}

//hash generation inspired from lab 37
int gen_hash_index(string str) {
    int sum = 0;
    for (int i = 0; i < str.length(); i++) {
        int j = (int) str[i];
        sum += j;
    }
    return sum;
}

//map population
map<int, song> populatesongs () {
    map<int, song> songs;
    songs[gen_hash_index("Dreams")] = {"Dreams", 4, 17};
    songs[gen_hash_index("Africa")] = {"Africa", 4, 55};
    songs[gen_hash_index("Hotel California")] = {"Hotel California", 6, 30};
    songs[gen_hash_index("Bohemian Rhapsody")] = {"Bohemian Rhapsody", 5, 55};
    songs[gen_hash_index("Blinding Lights")] = {"Blinding Lights", 3, 20};
    songs[gen_hash_index("Levitating")] = {"Levitating", 3, 23};
    songs[gen_hash_index("Billie Jean")] = {"Billie Jean", 4, 54};
    songs[gen_hash_index("Sweet Child O' Mine")] = {"Sweet Child O' Mine", 5, 56};
    songs[gen_hash_index("Smells Like Teen Spirit")] = {"Smells Like Teen Spirit", 5, 1};
    songs[gen_hash_index("Stairway to Heaven")] = {"Stairway to Heaven", 8, 2};
    songs[gen_hash_index("Imagine")] = {"Imagine", 3, 4};
    songs[gen_hash_index("Hey Jude")] = {"Hey Jude", 7, 11};
    songs[gen_hash_index("Wonderwall")] = {"Wonderwall", 4, 18};
    songs[gen_hash_index("Take On Me")] = {"Take On Me", 3, 48};
    songs[gen_hash_index("Mr. Brightside")] = {"Mr. Brightside", 3, 43};
    songs[gen_hash_index("Rolling in the Deep")] = {"Rolling in the Deep", 3, 48};
    songs[gen_hash_index("Shape of You")] = {"Shape of You", 3, 53};
    songs[gen_hash_index("Uptown Funk")] = {"Uptown Funk", 4, 30};
    songs[gen_hash_index("Viva la Vida")] = {"Viva la Vida", 4, 2};
    songs[gen_hash_index("Jolene")] = {"Jolene", 2, 42};
    songs[gen_hash_index("Yesterday")] = {"Yesterday", 2, 5};
    songs[gen_hash_index("Don't Stop Believin'")] = {"Don't Stop Believin'", 4, 10};
    songs[gen_hash_index("Livin' on a Prayer")] = {"Livin' on a Prayer", 4, 9};
    songs[gen_hash_index("Sweet Caroline")] = {"Sweet Caroline", 3, 21};
    songs[gen_hash_index("Lose Yourself")] = {"Lose Yourself", 5, 26};
    songs[gen_hash_index("Shake It Off")] = {"Shake It Off", 3, 39};
    songs[gen_hash_index("Happy")] = {"Happy", 3, 53};
    songs[gen_hash_index("Despacito")] = {"Despacito", 3, 49};
    songs[gen_hash_index("Thriller")] = {"Thriller", 5, 57};
    songs[gen_hash_index("Purple Rain")] = {"Purple Rain", 8, 41};
    songs[gen_hash_index("Superstition")] = {"Superstition", 4, 26};
    songs[gen_hash_index("Let It Be")] = {"Let It Be", 3, 50};
    songs[gen_hash_index("Hallelujah")] = {"Hallelujah", 4, 39};
    songs[gen_hash_index("Royals")] = {"Royals", 3, 10};
    songs[gen_hash_index("Radioactive")] = {"Radioactive", 3, 6};
    songs[gen_hash_index("Seven Nation Army")] = {"Seven Nation Army", 3, 52};
    songs[gen_hash_index("Using Somebody")] = {"Using Somebody", 3, 50};
    songs[gen_hash_index("Clocks")] = {"Clocks", 5, 7};
    songs[gen_hash_index("Believer")] = {"Believer", 3, 24};
    songs[gen_hash_index("Sunflower")] = {"Sunflower", 2, 38};
    songs[gen_hash_index("Stay")] = {"Stay", 2, 21};

    return songs;
}