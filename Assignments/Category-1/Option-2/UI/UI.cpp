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

void PrintTime(int seconds) {
    cout << seconds / 60 << ":" << setw(2) << setfill('0') << seconds % 60;
}

void PrintProgressBar(int elapsed, int total) {
    const int width = 30;
    int filled = (total > 0) ? elapsed * width / total : 0;

    cout << "\r[";
    for (int i = 0; i < width; i++) cout << (i < filled ? '#' : '-');
    cout << "] ";
    PrintTime(elapsed);
    cout << " / ";
    PrintTime(total);
    cout << "   " << flush;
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
    cout << "2. Play/Pause Music" << "\n";
    cout << "3. Play Next" << "\n";
    cout << "4. Play Previous" << "\n";
    cout << "5. Show history" << "\n";
    cout << "6. Show Queues" << "\n";
    cout << "7. Quit" << "\n";
    cout << "-------------" << "\n";
    cout << "Enter choice: " << "\n";
}

void BrowseLibrary(TLinkedList<TSong>& lib, TQueue<TSong>& wish, TQueue<TSong>& main, int libChoice) {
    bool esc = true;
    string message;

    while (esc) {
        ClearScreen();
        cout << "Press arrow keys to navigate library (left to go back, right to go forward) and then esc to go back" << endl;
        cout << " --- Song ---" << endl;
        cout << lib.GetObject(libChoice)->GetName() << endl;
        cout << "\npress a to add song to wish queue" << endl;
        cout << "Press b to add song to main queue" << endl;

        if (!message.empty()) {
            cout << "\n" << message << "\n";
            message.clear();
        }
        int dir = _getch();
        switch (dir) {
            case 75: if (libChoice <= 1){message = "Go back not possible(you are at the start of the library)";} else{libChoice--;} break;
            case 77: if (libChoice >= lib.GetCount()){message = "Not possible no more songs in library";} else {libChoice++;} break;
            case 97: wish.Enqueue(lib.GetObject(libChoice)); message = "Song added to wish queue"; break;
            case 98: main.Enqueue(lib.GetObject(libChoice)); message = "Song added to main queue"; break;
            case 27: ClearScreen(); esc = false; break;
        }
    }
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