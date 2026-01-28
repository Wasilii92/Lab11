#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Структура узла списка
struct Node {
    string data;
    Node* next;
    Node* prev;
};

// Функция для создания узла списка
Node* create_node(string data) {
    Node* node = new Node;  // Создаем новый узел
    node->data = data;  // Записываем данные в узел
    node->next = nullptr;  // Устанавливаем указатель на следующий узел как nullptr
    node->prev = nullptr;  // Устанавливаем указатель на предыдущий узел как nullptr
    return node;  // Возвращаем созданный узел
}

// Функция для создания пустого списка
Node* create_list() {
    return nullptr;  // Возвращаем nullptr, так как список пустой
}

// Функция для печати списка
void print_list(Node* head) {
    if (head == nullptr) {
        cout << "Список пустой" << endl;  // Если список пустой, выводим сообщение
        return;
    }
    Node* current = head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current != nullptr) {  // Пока не достигнут конец списка
        cout << current->data << " ";  // Выводим данные текущего узла
        current = current->next;  // Переходим к следующему узлу
    }
    cout << endl;  // Переходим на новую строку после печати списка
}

// Функция для добавления узла в начало списка
void add_first(Node** head, Node* new_node) {
    if (*head == nullptr) {  // Если список пустой
        *head = new_node;  // Устанавливаем новый узел как начало списка
        return;
    }
    new_node->next = *head;  // Устанавливаем указатель на следующий узел нового узла на текущее начало списка
    (*head)->prev = new_node;  // Устанавливаем указатель на предыдущий узел текущего начала списка на новый узел
    *head = new_node;  // Устанавливаем новый узел как начало списка
}

// Функция для добавления узла в конец списка
void add_last(Node** head, Node* new_node) {
    if (*head == nullptr) {  // Если список пустой
        *head = new_node;  // Устанавливаем новый узел как начало списка
        return;
    }
    Node* current = *head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current->next != nullptr) {  // Пока не достигнут конец списка
        current = current->next;  // Переходим к следующему узлу
    }
    current->next = new_node;  // Устанавливаем указатель на следующий узел текущего узла на новый узел
    new_node->prev = current;  // Устанавливаем указатель на предыдущий узел нового узла на текущий узел
}

// Функция для добавления узла после указанного узла
void add_after(Node* node, Node* new_node) {
    if (node == nullptr) {  // Если указанный узел не существует
        return;
    }
    new_node->next = node->next;  // Устанавливаем указатель на следующий узел нового узла на следующий узел указанного узла
    new_node->prev = node;  // Устанавливаем указатель на предыдущий узел нового узла на указанный узел
    if (node->next != nullptr) {  // Если следующий узел указанного узла существует
        node->next->prev = new_node;  // Устанавливаем указатель на предыдущий узел следующего узла указанного узла на новый узел
    }
    node->next = new_node;  // Устанавливаем указатель на следующий узел указанного узла на новый узел
}

// Функция для удаления первого узла из списка
void delete_first(Node** head) {
    if (*head == nullptr) {  // Если список пустой
        return;
    }
    Node* node_to_delete = *head;  // Устанавливаем указатель на узел для удаления на текущее начало списка
    *head = node_to_delete->next;  // Устанавливаем начало списка на следующий узел после удаляемого узла
    if (*head != nullptr) {  // Если новое начало списка существует
        (*head)->prev = nullptr;  // Устанавливаем указатель на предыдущий узел нового начала списка как nullptr
    }
    delete node_to_delete;  // Удаляем узел
}

// Функция для удаления последнего узла из списка
void delete_last(Node** head) {
    if (*head == nullptr) {  // Если список пустой
        return;
    }
    Node* current = *head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current->next != nullptr) {  // Пока не достигнут конец списка
        current = current->next;  // Переходим к следующему узлу
    }
    current->prev->next = nullptr;  // Устанавливаем указатель на следующий узел предыдущего узла текущего узла как nullptr
    delete current;  // Удаляем узел
}

// Функция для удаления узла из списка
void delete_node(Node** head, Node* node) {
    if (*head == nullptr || node == nullptr) {  // Если список пустой или указанный узел не существует
        return;
    }
    if (node == *head) {  // Если указанный узел является началом списка
        delete_first(head);  // Удаляем первый узел из списка
        return;
    }
    if (node->next == nullptr) {  // Если указанный узел является последним узлом списка
        delete_last(head);  // Удаляем последний узел из списка
        return;
    }
    node->prev->next = node->next;  // Устанавливаем указатель на следующий узел предыдущего узла указанного узла на следующий узел указанного узла
    node->next->prev = node->prev;  // Устанавливаем указатель на предыдущий узел следующего узла указанного узла на предыдущий узел указанного узла
    delete node;  // Удаляем узел
}

// Функция для записи списка в файл
void save_list_to_file(Node* head, string filename) {
    ofstream file(filename);  // Открываем файл для записи
    if (!file.is_open()) {  // Если не удалось открыть файл
        cout << "Не удалось открыть файл для записи" << endl;
        return;
    }
    Node* current = head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current != nullptr) {  // Пока не достигнут конец списка
        file << current->data << endl;  // Записываем данные текущего узла в файл
        current = current->next;  // Переходим к следующему узлу
    }
    file.close();  // Закрываем файл
}

// Функция для уничтожения списка
void destroy_list(Node* head) {
    Node* current = head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current != nullptr) {  // Пока не достигнут конец списка
        Node* next = current->next;  // Сохраняем указатель на следующий узел
        delete current;  // Удаляем текущий узел
        current = next;  // Переходим к следующему узлу
    }
}

// Функция для восстановления списка из файла
Node* restore_list_from_file(string filename) {
    ifstream file(filename);  // Открываем файл для чтения
    if (!file.is_open()) {  // Если не удалось открыть файл
        cout << "Не удалось открыть файл для чтения" << endl;
        return nullptr;
    }
    Node* head = nullptr;  // Инициализируем начало списка как nullptr
    string line;
    while (getline(file, line)) {  // Читаем строки из файла
        add_last(&head, create_node(line));  // Создаем узел с данными из строки и добавляем его в конец списка
    }
    file.close();  // Закрываем файл
    return head;  // Возвращаем начало списка
}

// Функция для удаления К первых элементов из списка
void delete_first_k_elements(Node** head, int k) {
    if (*head == nullptr || k <= 0) {  // Если список пустой или k <= 0
        return;
    }
    Node* current = *head;  // Устанавливаем указатель на текущий узел в начало списка
    while (k > 0 && current != nullptr) {  // Пока не удалены все K элементов или не достигнут конец списка
        Node* node_to_delete = current;  // Устанавливаем указатель на узел для удаления на текущий узел
        current = current->next;  // Переходим к следующему узлу
        delete node_to_delete;  // Удаляем узел
        k--;  // Уменьшаем счетчик удаленных элементов
    }
    *head = current;  // Устанавливаем начало списка на текущий узел
    if (*head != nullptr) {  // Если новое начало списка существует
        (*head)->prev = nullptr;  // Устанавливаем указатель на предыдущий узел нового начала списка как nullptr
    }
}

// Функция для добавления элемента после элемента, начинающегося с указанного символа
void add_after_element(Node* head, char character, Node* new_node) {
    if (head == nullptr || new_node == nullptr) {  // Если список пустой или новый узел не существует
        return;
    }
    Node* current = head;  // Устанавливаем указатель на текущий узел в начало списка
    while (current != nullptr) {  // Пока не достигнут конец списка
        if (current->data[0] == character) {  // Если первый символ данных текущего узла равен указанному символу
            add_after(current, new_node);  // Добавляем новый узел после текущего узла
            return;
        }
        current = current->next;  // Переходим к следующему узлу
    }
}

int main() {
    setlocale(LC_ALL, "Ru");  // Устанавливаем локаль для корректного отображения русских символов

    // Создаём список
    Node* head = create_list();

    // Добавляем несколько узлов в список
    add_first(&head, create_node("Здравствуйте,"));
    add_after(head, create_node("Андреевна"));
    add_after(head, create_node("Ольга"));
    add_last(&head, create_node("!"));

    // Выводим содержимое списка
    cout << "Содержимое списка: ";
    print_list(head);

    // Удаляем первые 2 элемента из списка
    delete_first_k_elements(&head, 2);

    // Выводим содержимое списка
    cout << "Содержимое списка после удаления первых 2 элементов: ";
    print_list(head);

    // Добавляем элемент после элемента, начинающегося с символа 'А'
    add_after_element(head, 'А', create_node("New"));

    // Выводим содержимое списка
    cout << "Содержимое списка после добавления элемента после элемента, начинающегося с символа 'А' ";
    print_list(head);

    // Записываем список в файл
    save_list_to_file(head, "list.txt");

    // Уничтожаем список
    destroy_list(head);

    // Восстанавливаем список из файла
    head = restore_list_from_file("list.txt");

    // Выводим содержимое списка
    cout << "Содержимое списка после восстановления из файла: ";
    print_list(head);

    // Уничтожаем список
    destroy_list(head);

    return 0;
}