//
// Created by mikae on 18.11.2026.
//

#include"UI.h"

void ClearScreen() {
    system("cls");
}

void PrintSong(TSong* song) {
    cout << song->GetName() << " - " << song->GetArtist() << "\n";
}



void ShowNowPlaying(TSong* song) {
    ClearScreen();
    cout << "== MUSIC PLAYER ==" << "\n";
    if (song == nullptr) {
        cout << "Now Playing: no song playing" << "\n";
        return;
    }

    cout << "Now Playing: "; PrintSong(song);
}

void PrintMainMenu() {
    cout << "1. Browse the Library" << "\n";
    cout << "2. Play next" << "\n";
    cout << "3. Play Previous" << "\n";
    cout << "4. Show history" << "\n";
    cout << "5. Quit" << "\n";
    cout << "-------------" << "\n";
    cout << "Enter choice: " << "\n";
}

void BrowseLibrary(TLinkedList<TSong>& lib, TQueue<TSong>& wish, TQueue<TSong>& main, int libChoice) {
    bool esc = true;
    string message;

    while (esc) {
        ClearScreen();
        cout << "Press 1 or 2 to navigate forwards and backwards through the library(1. to go back | 2. to go forward" << endl;
        cout << " --- Song ---" << endl;
        cout << lib.GetObject(libChoice)->GetName() << endl;
        cout << "\npress 3 to add song to wish queue" << endl;
        cout << "Press 4 to add song to main queue" << endl;
        cout << "Press 5 to exit to main screen" << endl;

        if (!message.empty()) {
            cout << "\n" << message << "\n";
            message.clear();
        }
        int dir;
        cin >> dir;
        switch (dir) {
            case 1: if (libChoice <= 1){message = "Go back not possible(you are at the start of the library)";} else{libChoice--;} break;
            case 2: if (libChoice >= lib.GetCount()){message = "Not possible no more songs in library";} else {libChoice++;} break;
            case 3: wish.Enqueue(lib.GetObject(libChoice)); message = "Song added to wish queue"; break;
            case 4: main.Enqueue(lib.GetObject(libChoice)); message = "Song added to main queue"; break;
            case 5: ClearScreen(); esc = false; break;
        }
    }
}



void HistoryScreen(TStack<TSong> &history) {
    bool showScreen = true;
    while (showScreen) {
        ClearScreen();
        cout << "--- Music History ---" << endl;
        history.PrintElements();
        cout << "press 1 to exit to main menu" << endl;
        int option;
        cin >> option;
        switch (option) {
            case 1: showScreen = false; break;
        }
    }
    return;
}





void testData(TLinkedList<TSong>* list) {
    TSong* a = new TSong("Savner en Person", "Marstein", "Singel", 3, 20);
    TSong* b = new TSong("Postkort", "Gjenfodt Kultur", "Roser", 2, 30);
    TSong* c = new TSong("Kom og betal", "Undergrunn", "UG", 2, 10);
    TSong* d = new TSong("Fa det pa", "Kjartan Lauritsen", "per", 4, 0);

    list->Append(a);
    list->Append(b);
    list->Append(c);
    list->Append(d);
}