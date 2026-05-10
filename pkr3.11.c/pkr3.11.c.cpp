#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <windows.h> // Для налаштування української мови в консолі

using namespace std;

// --- Структури даних ---
struct Subscriber {
    string phoneNumber;
    string ownerName;
};

struct ListNode {
    Subscriber data;
    ListNode* next;
};

// --- Допоміжні функції ---
void clearInput() {
    cin.clear();
    // Дужки навколо max запобігають конфлікту з бібліотекою windows.h
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

int getIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Помилка: введіть коректне числове значення.\n";
        clearInput();
    }
}

// --- Функції для роботи зі списком ---
ListNode* createNode(const Subscriber& sub) {
    ListNode* newNode = new ListNode;
    newNode->data = sub;
    newNode->next = nullptr;
    return newNode;
}

void addSubscriber(ListNode*& head, const Subscriber& sub) {
    ListNode* newNode = createNode(sub);
    if (!head) {
        head = newNode;
    }
    else {
        ListNode* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newNode;
    }
}

bool removeSubscriber(ListNode*& head, const string& phone) {
    if (!head) return false;

    if (head->data.phoneNumber == phone) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    ListNode* current = head;
    while (current->next && current->next->data.phoneNumber != phone) {
        current = current->next;
    }

    if (current->next) {
        ListNode* temp = current->next;
        current->next = current->next->next;
        delete temp;
        return true;
    }
    return false;
}

void printList(const ListNode* head) {
    if (!head) {
        cout << "Картотека порожня.\n";
        return;
    }
    const ListNode* current = head;
    cout << "----------------------------------------\n";
    while (current) {
        cout << "Телефон: " << current->data.phoneNumber
            << " | Власник: " << current->data.ownerName << "\n";
        current = current->next;
    }
    cout << "----------------------------------------\n";
}

ListNode* findSubscriber(ListNode* head, const string& phone) {
    ListNode* current = head;
    while (current) {
        if (current->data.phoneNumber == phone) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void sortList(ListNode* head) {
    if (!head || !head->next) return;
    bool swapped;
    ListNode* current;
    ListNode* lastSorted = nullptr;

    do {
        swapped = false;
        current = head;
        while (current->next != lastSorted) {
            if (current->data.phoneNumber > current->next->data.phoneNumber) {
                swap(current->data, current->next->data);
                swapped = true;
            }
            current = current->next;
        }
        lastSorted = current;
    } while (swapped);
}

void freeList(ListNode*& head) {
    while (head) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// --- Функції файлових операцій ---
bool saveListToFile(const ListNode* head, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;

    const ListNode* current = head;
    while (current) {
        file << current->data.phoneNumber << '\n';
        file << current->data.ownerName << '\n';
        current = current->next;
    }
    file.close();
    return true;
}

bool loadListFromFile(ListNode*& head, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    freeList(head); // Очищаємо поточний список перед завантаженням
    Subscriber sub;
    while (getline(file, sub.phoneNumber) && getline(file, sub.ownerName)) {
        addSubscriber(head, sub);
    }
    file.close();
    return true;
}

// --- Бізнес-логіка (Варіант 18) ---
double calculatePayment(int minutes, double ratePerMinute) {
    return minutes * ratePerMinute;
}

void processPaymentRequest(ListNode* head) {
    string phone;
    cout << "Введіть номер телефону: ";
    getline(cin, phone);

    ListNode* subNode = findSubscriber(head, phone);
    if (!subNode) {
        cout << "Помилка: абонента з таким номером не знайдено.\n";
        return;
    }

    int minutes = getIntInput("Введіть тривалість розмови (хв): ");
    double rate = 2.50; // Тариф: 2.50 грн за хвилину
    double total = calculatePayment(minutes, rate);

    cout << "\n--- КВИТАНЦІЯ НА ОПЛАТУ ---\n";
    cout << "Абонент: " << subNode->data.ownerName << "\n";
    cout << "Телефон: " << subNode->data.phoneNumber << "\n";
    cout << "До сплати: " << total << " грн.\n";
    cout << "---------------------------\n";
}

// --- Головне меню ---
void showMenu() {
    cout << "\n=== МЕНЮ (СПИСОК) ===\n";
    cout << "1. Додати абонента\n";
    cout << "2. Вилучити абонента\n";
    cout << "3. Переглянути картотеку\n";
    cout << "4. Відсортувати картотеку (за номером)\n";
    cout << "5. Зберегти у файл\n";
    cout << "6. Завантажити з файлу\n";
    cout << "7. Сформувати рахунок за розмову\n";
    cout << "0. Вихід\n";
    cout << "=====================\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    ListNode* head = nullptr;
    int choice;
    string filename, phone;
    Subscriber tempSub;

    do {
        showMenu();
        choice = getIntInput("Оберіть дію: ");

        switch (choice) {
        case 1:
            cout << "Введіть номер телефону: ";
            getline(cin, tempSub.phoneNumber);
            cout << "Введіть ПІБ власника: ";
            getline(cin, tempSub.ownerName);
            addSubscriber(head, tempSub);
            cout << "Абонента додано.\n";
            break;
        case 2:
            cout << "Введіть номер телефону для вилучення: ";
            getline(cin, phone);
            if (removeSubscriber(head, phone)) {
                cout << "Абонента успішно вилучено.\n";
            }
            else {
                cout << "Абонента не знайдено.\n";
            }
            break;
        case 3:
            printList(head);
            break;
        case 4:
            sortList(head);
            cout << "Картотеку відсортовано.\n";
            break;
        case 5:
            cout << "Введіть ім'я файлу (наприклад, data.txt): ";
            getline(cin, filename);
            if (saveListToFile(head, filename)) cout << "Дані збережено.\n";
            else cout << "Помилка запису у файл.\n";
            break;
        case 6:
            cout << "Введіть ім'я файлу (наприклад, data.txt): ";
            getline(cin, filename);
            if (loadListFromFile(head, filename)) cout << "Дані завантажено.\n";
            else cout << "Помилка читання файлу.\n";
            break;
        case 7:
            processPaymentRequest(head);
            break;
        case 0:
            cout << "Завершення роботи...\n";
            break;
        default:
            cout << "Невірна дія. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    freeList(head);
    return 0;
}