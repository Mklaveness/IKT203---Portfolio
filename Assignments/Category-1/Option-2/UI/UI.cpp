#include"UI.h"
#include<iostream>

void ClearScreen() {
    std::cout << "\033[2J\033[H" << std::flush;
}

void PrintSong(TSong* song) {
    std::cout << song->GetName() << " - " << song->GetArtist() << "\n";
}


void ShowNowPlaying(TSong* song) {
    ClearScreen();
    std::cout << "== MUSIC PLAYER ==" << "\n";
    if (song == nullptr) {
        std::cout << "Now Playing: no song playing" << "\n";
        return;
    }

    std::cout << "Now Playing: "; PrintSong(song);
}

void PrintMainMenu() {
    std::cout << "1. Browse the Library" << "\n";
    std::cout << "2. Play next" << "\n";
    std::cout << "3. Play Previous" << "\n";
    std::cout << "4. Show history" << "\n";
    std::cout << "5. Quit" << "\n";
    std::cout << "-------------" << "\n";
    std::cout << "Enter choice: " << "\n";
}


void PrintMessage(const std::string& message) {
    if (!message.empty()) std::cout << "\n" << message << "\n";
}

void PrintBrowseScreen(TSong* song, const std::string& message) {
    ClearScreen();
    std::cout << "1. BACK | 2. FORWARD\n";
    std::cout << "--- Song ---\n";
    PrintSong(song);
    std::cout << "\n3. Add song to wish queue\n";
    std::cout << "4. Add song to main queue\n";
    std::cout << "5. Exit to main screen\n";
    PrintMessage(message);
}

void PrintHistoryScreen(TStack<TSong>& history) {
    ClearScreen();
    std::cout << "--- Music History ---\n";
    history.PrintElements();
    std::cout << "\n1. Exit to main menu\n";
}


#include <limits>

int ReadChoice() {
    int choice = 0;
    std::cin >> choice;

    if (std::cin.eof()) {
        return INPUT_ENDED;
    }
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 0;
    }
    return choice;
}