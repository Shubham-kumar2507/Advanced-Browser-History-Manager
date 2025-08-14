#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
using namespace std;

const int MAX_HISTORY = 100;

struct HistoryEntry {
    string url;
    string title;
    string timestamp;
    int visitCount;
    
    HistoryEntry() : visitCount(1) {}
};

class BrowserHistory {
private:
    HistoryEntry history[MAX_HISTORY];
    int currentIndex;
    int totalEntries;
    
    string getCurrentTimestamp() {
        time_t now = time(0);
        char* timeStr = ctime(&now);
        string timestamp = timeStr;
        timestamp.pop_back(); // Remove newline
        return timestamp;
    }
    
public:
    BrowserHistory() {
        currentIndex = -1;
        totalEntries = 0;
        loadHistory();
    }
    
    ~BrowserHistory() {
        saveHistory();
    }
    
    void visitPage(const string& url, const string& title = "") {
        // Check if URL already exists
        for (int i = 0; i < totalEntries; i++) {
            if (history[i].url == url) {
                history[i].visitCount++;
                history[i].timestamp = getCurrentTimestamp();
                currentIndex = i;
                cout << "Revisited: " << url << " (Visit count: " << history[i].visitCount << ")" << endl;
                return;
            }
        }
        
        // Add new entry
        if (totalEntries >= MAX_HISTORY) {
            // Remove oldest entry
            for (int i = 0; i < MAX_HISTORY - 1; i++) {
                history[i] = history[i + 1];
            }
            totalEntries = MAX_HISTORY - 1;
            if (currentIndex > 0) currentIndex--;
        }
        
        currentIndex = totalEntries;
        history[totalEntries].url = url;
        history[totalEntries].title = title.empty() ? "Untitled" : title;
        history[totalEntries].timestamp = getCurrentTimestamp();
        history[totalEntries].visitCount = 1;
        totalEntries++;
        
        cout << "Visited: " << url << endl;
    }
    
    void goBack() {
        if (currentIndex <= 0) {
            cout << "No previous page to go back to.\n";
            return;
        }
        currentIndex--;
        cout << "Went back to: " << history[currentIndex].url << endl;
        cout << "Title: " << history[currentIndex].title << endl;
    }
    
    void goForward() {
        if (currentIndex >= totalEntries - 1) {
            cout << "No next page to go forward to.\n";
            return;
        }
        currentIndex++;
        cout << "Went forward to: " << history[currentIndex].url << endl;
        cout << "Title: " << history[currentIndex].title << endl;
    }
    
    void currentPage() {
        if (currentIndex == -1) {
            cout << "No pages visited yet.\n";
        } else {
            cout << "Current page: " << history[currentIndex].url << endl;
            cout << "Title: " << history[currentIndex].title << endl;
            cout << "Last visited: " << history[currentIndex].timestamp << endl;
            cout << "Visit count: " << history[currentIndex].visitCount << endl;
        }
    }
    
    void showFullHistory() {
        if (totalEntries == 0) {
            cout << "No history available.\n";
            return;
        }
        
        cout << "\n" << setfill('=') << setw(80) << "" << setfill(' ') << "\n";
        cout << "                        BROWSER HISTORY\n";
        cout << setfill('=') << setw(80) << "" << setfill(' ') << "\n";
        
        for (int i = totalEntries - 1; i >= 0; i--) {
            cout << (i == currentIndex ? ">>> " : "    ");
            cout << left << setw(3) << (i + 1) << ". ";
            cout << setw(30) << history[i].url.substr(0, 30);
            cout << setw(20) << history[i].title.substr(0, 20);
            cout << "Visits: " << setw(3) << history[i].visitCount;
            cout << " | " << history[i].timestamp << endl;
        }
        cout << setfill('=') << setw(80) << "" << setfill(' ') << "\n";
    }
    
    void searchHistory() {
        string keyword;
        cout << "Enter search keyword: ";
        cin.ignore();
        getline(cin, keyword);
        
        bool found = false;
        cout << "\nSearch results for '" << keyword << "':\n";
        cout << setfill('-') << setw(60) << "" << setfill(' ') << "\n";
        
        for (int i = 0; i < totalEntries; i++) {
            if (history[i].url.find(keyword) != string::npos || 
                history[i].title.find(keyword) != string::npos) {
                cout << setw(30) << history[i].url.substr(0, 30);
                cout << setw(20) << history[i].title.substr(0, 20);
                cout << "Visits: " << history[i].visitCount << endl;
                found = true;
            }
        }
        
        if (!found) {
            cout << "No matching entries found.\n";
        }
    }
    
    void clearHistory() {
        char confirm;
        cout << "Are you sure you want to clear all history? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            totalEntries = 0;
            currentIndex = -1;
            cout << "History cleared successfully.\n";
        }
    }
    
    void showMostVisited() {
        if (totalEntries == 0) {
            cout << "No history available.\n";
            return;
        }
        
        // Simple bubble sort by visit count
        HistoryEntry temp[MAX_HISTORY];
        for (int i = 0; i < totalEntries; i++) {
            temp[i] = history[i];
        }
        
        for (int i = 0; i < totalEntries - 1; i++) {
            for (int j = 0; j < totalEntries - i - 1; j++) {
                if (temp[j].visitCount < temp[j + 1].visitCount) {
                    HistoryEntry tempEntry = temp[j];
                    temp[j] = temp[j + 1];
                    temp[j + 1] = tempEntry;
                }
            }
        }
        
        cout << "\n--- MOST VISITED PAGES ---\n";
        cout << setfill('-') << setw(60) << "" << setfill(' ') << "\n";
        
        int displayCount = (totalEntries < 10) ? totalEntries : 10;
        for (int i = 0; i < displayCount; i++) {
            cout << setw(3) << (i + 1) << ". ";
            cout << setw(30) << temp[i].url.substr(0, 30);
            cout << "(" << temp[i].visitCount << " visits)" << endl;
        }
    }
    
    void bookmarkPage() {
        if (currentIndex == -1) {
            cout << "No current page to bookmark.\n";
            return;
        }
        
        ofstream file("bookmarks.txt", ios::app);
        if (file) {
            file << history[currentIndex].url << " | " 
                 << history[currentIndex].title << " | "
                 << getCurrentTimestamp() << endl;
            cout << "Page bookmarked successfully!\n";
        } else {
            cout << "Error saving bookmark.\n";
        }
        file.close();
    }
    
    void showBookmarks() {
        ifstream file("bookmarks.txt");
        if (!file) {
            cout << "No bookmarks found.\n";
            return;
        }
        
        cout << "\n--- BOOKMARKS ---\n";
        cout << setfill('-') << setw(60) << "" << setfill(' ') << "\n";
        
        string line;
        int count = 1;
        while (getline(file, line)) {
            cout << count++ << ". " << line << endl;
        }
        file.close();
    }
    
    void saveHistory() {
        ofstream file("browser_history.txt");
        if (file) {
            file << totalEntries << " " << currentIndex << endl;
            for (int i = 0; i < totalEntries; i++) {
                file << history[i].url << endl;
                file << history[i].title << endl;
                file << history[i].timestamp << endl;
                file << history[i].visitCount << endl;
            }
        }
        file.close();
    }
    
    void loadHistory() {
        ifstream file("browser_history.txt");
        if (file) {
            file >> totalEntries >> currentIndex;
            file.ignore();
            
            for (int i = 0; i < totalEntries; i++) {
                getline(file, history[i].url);
                getline(file, history[i].title);
                getline(file, history[i].timestamp);
                file >> history[i].visitCount;
                file.ignore();
            }
        }
        file.close();
    }
};

int main() {
    BrowserHistory bh;
    int choice;
    string url, title;
    
    do {
        cout << "\n=== ADVANCED BROWSER HISTORY MANAGER ===\n";
        cout << "1. Visit New Page\n";
        cout << "2. Go Back\n";
        cout << "3. Go Forward\n";
        cout << "4. Show Current Page\n";
        cout << "5. Show Full History\n";
        cout << "6. Search History\n";
        cout << "7. Most Visited Pages\n";
        cout << "8. Bookmark Current Page\n";
        cout << "9. Show Bookmarks\n";
        cout << "10. Clear History\n";
        cout << "11. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Enter URL: ";
                cin.ignore();
                getline(cin, url);
                cout << "Enter Page Title (optional): ";
                getline(cin, title);
                bh.visitPage(url, title);
                break;
            case 2: bh.goBack(); break;
            case 3: bh.goForward(); break;
            case 4: bh.currentPage(); break;
            case 5: bh.showFullHistory(); break;
            case 6: bh.searchHistory(); break;
            case 7: bh.showMostVisited(); break;
            case 8: bh.bookmarkPage(); break;
            case 9: bh.showBookmarks(); break;
            case 10: bh.clearHistory(); break;
            case 11: 
                cout << "Exiting Browser History Manager.\n";
                break;
            default: 
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 11);
    
    return 0;
}
