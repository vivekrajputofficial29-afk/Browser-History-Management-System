
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string url;
    Node* prev;
    Node* next;

    Node(string url) {
        this->url = url;
        prev = nullptr;
        next = nullptr;
    }
};

class BrowserHistory {
private:
    Node* head;
    Node* tail;
    Node* current;

public:
    BrowserHistory() {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }

    // 1. Visit a new page
    void visitPage(string url) {
        Node* newNode = new Node(url);

        if (current == nullptr) {
            head = tail = current = newNode;
        } 
        else {
            // Clear forward history
            Node* temp = current->next;

            while (temp != nullptr) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }

            current->next = newNode;
            newNode->prev = current;

            tail = newNode;
            current = newNode;
        }

        cout << "Visited: " << url << endl;
    }

    // 2. Move backward
    void goBack() {
        if (current == nullptr || current->prev == nullptr) {
            cout << "No previous page available!\n";
            return;
        }

        current = current->prev;
        cout << "Current Page: " << current->url << endl;
    }

    // 3. Move forward
    void goForward() {
        if (current == nullptr || current->next == nullptr) {
            cout << "No forward page available!\n";
            return;
        }

        current = current->next;
        cout << "Current Page: " << current->url << endl;
    }

    // 4. Display complete history
    void displayHistory() {
        if (head == nullptr) {
            cout << "History is empty!\n";
            return;
        }

        Node* temp = head;

        cout << "\n--- Browser History ---\n";

        while (temp != nullptr) {
            cout << temp->url;

            if (temp == current)
                cout << "  <-- Current Page";

            cout << endl;
            temp = temp->next;
        }
    }

    // 5. Search URL or keyword
    void searchHistory(string keyword) {
        Node* temp = head;
        bool found = false;

        while (temp != nullptr) {
            if (temp->url.find(keyword) != string::npos) {
                cout << "Found: " << temp->url << endl;
                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "No matching URL found!\n";
    }

    // 6. Delete a specific URL
    void deletePage(string url) {
        Node* temp = head;

        while (temp != nullptr && temp->url != url) {
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "URL not found!\n";
            return;
        }

        if (temp->prev != nullptr)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next != nullptr)
            temp->next->prev = temp->prev;
        else
            tail = temp->prev;

        if (current == temp)
            current = temp->next ? temp->next : temp->prev;

        delete temp;

        cout << "Page deleted successfully!\n";
    }

    // 7. Delete history within a range (1-based)
    void deleteRange(int start, int end) {
        if (start < 1 || end < start) {
            cout << "Invalid range!\n";
            return;
        }

        Node* temp = head;
        int position = 1;

        while (temp != nullptr && position < start) {
            temp = temp->next;
            position++;
        }

        if (temp == nullptr) {
            cout << "Invalid range!\n";
            return;
        }

        while (temp != nullptr && position <= end) {
            Node* nextNode = temp->next;

            if (temp->prev != nullptr)
                temp->prev->next = temp->next;
            else
                head = temp->next;

            if (temp->next != nullptr)
                temp->next->prev = temp->prev;
            else
                tail = temp->prev;

            if (current == temp)
                current = nextNode ? nextNode : temp->prev;

            delete temp;
            temp = nextNode;
            position++;
        }

        cout << "History range deleted successfully!\n";
    }

    // 8. Clear complete history
    void clearHistory() {
        Node* temp = head;

        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        head = tail = current = nullptr;

        cout << "Complete history cleared!\n";
    }

    ~BrowserHistory() {
        clearHistory();
    }
};

int main() {
    BrowserHistory browser;
    int choice;

    do {
        cout << "\n===== BROWSER HISTORY SYSTEM =====\n";
        cout << "1. Visit New Page\n";
        cout << "2. Go Back\n";
        cout << "3. Go Forward\n";
        cout << "4. Display History\n";
        cout << "5. Search History\n";
        cout << "6. Delete Specific Page\n";
        cout << "7. Delete History Range\n";
        cout << "8. Clear Complete History\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        string url, keyword;
        int start, end;

        switch (choice) {
            case 1:
                cout << "Enter URL: ";
                cin >> url;
                browser.visitPage(url);
                break;

            case 2:
                browser.goBack();
                break;

            case 3:
                browser.goForward();
                break;

            case 4:
                browser.displayHistory();
                break;

            case 5:
                cout << "Enter URL or keyword: ";
                cin >> keyword;
                browser.searchHistory(keyword);
                break;

            case 6:
                cout << "Enter URL to delete: ";
                cin >> url;
                browser.deletePage(url);
                break;

            case 7:
                cout << "Enter starting and ending positions: ";
                cin >> start >> end;
                browser.deleteRange(start, end);
                break;

            case 8:
                browser.clearHistory();
                break;

            case 0:
                cout << "Exiting Browser History System!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
