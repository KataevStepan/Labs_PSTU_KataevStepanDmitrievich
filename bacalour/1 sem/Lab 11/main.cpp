
#include <iostream>
#include <vector>
#include <clocale>
using namespace std;

// 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК

struct Node 
{
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

struct List
{
    Node* head;
    Node* tail;
    int size = 0;
    List()
    {
        head = nullptr; tail = nullptr;
    }

    // Добавление в начало
    void pushFront(int value)
    {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    // Добавление в конец
    void pushBack(int value)
    {
        Node* newNode = new Node(value);

        if (!head)
        {
            head = newNode;
            return;
        }

        Node* current = head;

        while (current->next)
            current = current->next;

        current->next = newNode;
    }

    // Добавление по индексу
    void insertAt(int index, int value)
    {
        if (index < 0) return;

        if (index == 0)
        {
            pushFront(value);
            return;
        }

        Node* current = head;

        for (int i = 0; current && i < index - 1; i++)
            current = current->next;

        if (!current) return;

        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value)
    {
        if (!head) return;

        if (head->data == target)
        {
            pushFront(value);
            return;
        }

        Node* current = head;

        while (current->next && current->next->data != target)
        {
            current = current->next;
        }

        if (!current->next) return;

        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
    }

    // Добавление после заданного элемента
    void insertAfter(int target, int value)
    {
        Node* current = head;

        while (current && current->data != target)
            current = current->next;

        if (!current) return;

        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
    }

    // Удаление элемента по индексу
    void deleteAt(int index)
    {
        if (!head || index < 0) return;

        if (index == 0)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* current = head;

        for (int i = 0; current->next && i < index - 1; i++)
        {
            current = current->next;
        }

        if (!current->next) return;

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
    }

    // Добавление k элементов начиная с индекса
    void insertK(int index, vector<int> values)
    {
        for (int value : values)
        {
            insertAt(index++, value);
        }
    }

    // Удаление k элементов начиная с индекса
    void deleteK(int index, int k)
    {
        for (int i = 0; i < k; i++)
        {
            deleteAt(index);
        }
    }

    // Сортировка вставками
    void insertionSort(bool ascending)
    {
        Node* sorted = nullptr;
        Node* current = head;
        int step = 1;

        cout << "\nНачальное состояние списка:\n";
        print();

        while (current)
        {
            Node* next = current->next;

            if (!sorted ||
                (ascending ? current->data < sorted->data
                        : current->data > sorted->data))
            {
                current->next = sorted;
                sorted = current;
            }
            else
            {
                Node* temp = sorted;

                while (temp->next &&
                    (ascending ? temp->next->data <= current->data
                            : temp->next->data >= current->data))
                {
                    temp = temp->next;
                }

                current->next = temp->next;
                temp->next = current;
            }

            cout << "\nШаг " << step
                << ". Вставляем элемент: "
                << current->data << endl;

            cout << "Состояние списка: ";

            Node* show = sorted;
            while (show)
            {
                cout << show->data << " -> ";
                show = show->next;
            }

            cout << "NULL\n";

            current = next;
            step++;
        }

        head = sorted;

        // Обновление хвоста списка
        tail = nullptr;
        Node* temp = head;

        while (temp)
        {
            tail = temp;
            temp = temp->next;
        }

        cout << "\nИтоговый отсортированный список:\n";
        print();
    }

    // Полное удаление списка
    void clear()
    {
        while (head)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        head = nullptr;
    }

    // Вывод списка
    void print()
    {
        Node* current = head;

        while (current)
        {
            cout << current->data << " -> ";
            current = current->next;
        }

        cout << "NULL\n";
    }
};

// 2. ДВУНАПРАВЛЕННЫЙ СПИСОК

struct DNode
{
    int data;
    DNode* next;
    DNode* prev;

    DNode(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

struct DList
{
    DNode* head;
    DNode* tail;
    int size = 0;
    DList()
    {
        head = nullptr;
        tail = nullptr;
    }

    // Добавление в начало
    void pushFront(int value)
    {
        DNode* newNode = new DNode(value);

        newNode->next = head;

        if (head)
            head->prev = newNode;
        else
            tail = newNode;

        head = newNode;
    }

    // Добавление в конец
    void pushBack(int value)
    {
        DNode* newNode = new DNode(value);

        newNode->prev = tail;

        if (tail)
            tail->next = newNode;
        else
            head = newNode;

        tail = newNode;
    }

    // Получение элемента по индексу
    DNode* getNode(int index)
    {
        if (index < 0) return nullptr;

        DNode* current = head;

        for (int i = 0; current && i < index; i++)
        {
            current = current->next;
        }

        return current;
    }

    // Добавление по индексу
    void insertAt(int index, int value)
    {
        if (index < 0) return;

        if (index == 0)
        {
            pushFront(value);
            return;
        }

        DNode* current = getNode(index);

        if (!current)
        {
            if (getNode(index - 1))
                pushBack(value);
            return;
        }

        DNode* newNode = new DNode(value);

        newNode->next = current;
        newNode->prev = current->prev;

        current->prev->next = newNode;
        current->prev = newNode;
    }

    // Добавление перед заданным элементом
    void insertBefore(int target, int value)
    {
        DNode* current = head;

        while (current && current->data != target)
            current = current->next;

        if (!current) return;

        if (current == head)
        {
            pushFront(value);
            return;
        }

        DNode* newNode = new DNode(value);

        newNode->prev = current->prev;
        newNode->next = current;

        current->prev->next = newNode;
        current->prev = newNode;
    }

    // Добавление после заданного элемента
    void insertAfter(int target, int value)
    {
        DNode* current = head;

        while (current && current->data != target)
            current = current->next;

        if (!current) return;

        if (current == tail)
        {
            pushBack(value);
            return;
        }

        DNode* newNode = new DNode(value);

        newNode->next = current->next;
        newNode->prev = current;

        current->next->prev = newNode;
        current->next = newNode;
    }

    // Удаление по индексу
    void deleteAt(int index)
    {
        DNode* current = getNode(index);

        if (!current) return;

        if (current->prev)
            current->prev->next = current->next;
        else
            head = current->next;

        if (current->next)
            current->next->prev = current->prev;
        else
            tail = current->prev;

        delete current;
    }

    // Добавление k элементов
    void insertK(int index, vector<int> values)
    {
        for (int value : values)
        {
            insertAt(index++, value);
        }
    }

    // Удаление k элементов
    void deleteK(int index, int k)
    {
        for (int i = 0; i < k; i++)
        {
            deleteAt(index);
        }
    }

    // Сортировка вставками
    
    void insertionSort(bool ascending)
    {
        if (!head) return;

        DNode* current = head->next;
        int step = 1;

        cout << "\nНачальное состояние списка:\n";
        print();

        while (current)
        {
            int value = current->data;
            DNode* temp = current->prev;

            // Поиск правильного места для вставки
            while (temp &&
                (ascending ? temp->data > value
                        : temp->data < value))
            {
                temp->next->data = temp->data;
                temp = temp->prev;
            }

            // Вставка элемента
            if (temp)
                temp->next->data = value;
            else
                head->data = value;

            cout << "\nШаг " << step
                << ". Вставляем элемент: "
                << value << endl;

            cout << "Состояние списка: ";
            print();

            current = current->next;
            step++;
        }

        cout << "\nИтоговый отсортированный список:\n";
        print();
    }

    // Полное удаление списка
    void clear()
    {
        while (head)
        {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }

        head = nullptr;
        tail = nullptr;
    }

    // Вывод списка слева направо
    void print()
    {
        DNode* current = head;

        while (current)
        {
            cout << current->data << " <-> ";
            current = current->next;
        }

        cout << "NULL\n";
    }
};

int main()
{
    setlocale(LC_ALL, ".65001");

    List s;
    DList d;

    cout << "СОЗДАНИЕ СПИСКОВ\n";

    for (int i = 1; i <= 5; i++)
    {
        s.pushBack(i * 10);
        d.pushBack(i * 10);
    }

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nДОБАВЛЕНИЕ ЭЛЕМЕНТОВ\n";

    s.pushFront(5);
    d.pushFront(5);

    s.pushBack(60);
    d.pushBack(60);

    s.insertAt(2, 15);
    d.insertAt(2, 15);

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ\n";

    s.insertBefore(20, 17);
    d.insertBefore(20, 17);

    s.insertAfter(30, 35);
    d.insertAfter(30, 35);

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ\n";

    vector<int> values = {100, 200, 300};

    s.insertK(2, values);
    d.insertK(2, values);

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nУДАЛЕНИЕ K ЭЛЕМЕНТОВ\n";

    s.deleteK(2, 3);
    d.deleteK(2, 3);

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nСОРТИРОВКА ПО УБЫВАНИЮ\n";

    s.insertionSort(false);
    d.insertionSort(false);

    cout << "\nОднонаправленный список:\n";
    s.print();

    cout << "\nДвунаправленный список:\n";
    d.print();

    cout << "\nПОЛНОЕ УДАЛЕНИЕ СПИСКОВ\n";

    s.clear();
    d.clear();

    cout << "\nОднонаправленный список после удаления:\n";
    s.print();

    cout << "\nДвунаправленный список после удаления:\n";
    d.print();

    return 0;
}