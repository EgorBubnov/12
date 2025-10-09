#include <iostream>
#include <cstring>
#include <limits>

using namespace std;

const int MAX_SIZE = 100;

class StaticArray {
private:
    int data[MAX_SIZE];
    int size;

public:

    StaticArray() : size(0) {
        memset(data, 0, sizeof(data));
    }

    bool add(int key) {
        if (size >= MAX_SIZE) {
            cout << "Массив полон! Невозможно добавить элемент." << endl;
            return false;
        }
        data[size++] = key;
        return true;
    }

 
    void removeFromPosition(int position) {
        if (position < 0 || position >= size) {
            cout << "Неверная позиция!" << endl;
            return;
        }

   
        for (int i = position; i < size - 1; i++) {
            data[i] = data[i + 1];
        }
        data[size - 1] = 0; 
        size--;
        cout << "Элемент на позиции " << position << " удален." << endl;
    }


    bool addWithKey(int key, int position) {
        if (position < 0 || position > size || size >= MAX_SIZE) {
            cout << "Неверная позиция или массив полон!" << endl;
            return false;
        }

   
        for (int i = size; i > position; i--) {
            data[i] = data[i - 1];
        }
        data[position] = key;
        size++;
        cout << "Элемент " << key << " добавлен на позицию " << position << endl;
        return true;
    }


    void display() {
        if (size == 0) {
            cout << "Массив пуст." << endl;
            return;
        }
        
        cout << "Текущий массив: [";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << "]" << endl;
        cout << "Размер: " << size << "/" << MAX_SIZE << endl;
    }


    int getSize() {
        return size;
    }

   
    int getElement(int index) {
        if (index >= 0 && index < size) {
            return data[index];
        }
        return -1; 
    }
};


int getSafeInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail()) {
            cout << "Неверный ввод! Пожалуйста, введите целое число." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}


int getSafeIntInRange(const string& prompt, int minVal, int maxVal) {
    while (true) {
        int value = getSafeInt(prompt);
        if (value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Пожалуйста, введите значение от " << minVal << " до " << maxVal << "." << endl;
    }
}


void showMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Добавить элемент в конец" << endl;
    cout << "2. Удалить элемент с позиции" << endl;
    cout << "3. Добавить элемент на позицию" << endl;
    cout << "4. Показать массив" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

int main() {
    StaticArray arr;
    int choice, value, position;

    cout << "=== УПРАВЛЕНИЕ СТАТИЧЕСКИМ МАССИВОМ ===" << endl;
    
    do {
        showMenu();
        choice = getSafeIntInRange("", 0, 5);

        switch (choice) {
            case 1: {
                // Добавить элемент в конец
                value = getSafeInt("Введите значение для добавления: ");
                if (arr.add(value)) {
                    cout << "Элемент " << value << " успешно добавлен." << endl;
                }
                arr.display();
                break;
            }

            case 2: {
                // Удалить элемент с позиции
                if (arr.getSize() == 0) {
                    cout << "Массив пуст! Нечего удалять." << endl;
                    break;
                }
                position = getSafeIntInRange(
                    "Введите позицию для удаления (0-" + to_string(arr.getSize()-1) + "): ", 
                    0, arr.getSize()-1
                );
                arr.removeFromPosition(position);
                arr.display();
                break;
            }

            case 3: {
                // Добавить элемент на позицию
                value = getSafeInt("Введите значение для добавления: ");
                position = getSafeIntInRange(
                    "Введите позицию для вставки (0-" + to_string(arr.getSize()) + "): ", 
                    0, arr.getSize()
                );
                if (arr.addWithKey(value, position)) {
                    cout << "Элемент успешно добавлен." << endl;
                }
                arr.display();
                break;
            }

            case 4: {
                // Показать массив
                arr.display();
                break;
            }

           

            case 0: {
                cout << "Выход из программы." << endl;
                break;
            }
        }

        if (choice != 0) {
            cout <<
