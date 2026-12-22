#include <iostream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

struct Queue
{
    Node* front;
    Node* rear;
};

void init(Queue& q)
{
    q.front = nullptr;
    q.rear = nullptr;
}

bool isEmpty(Queue q)
{
    return q.front == nullptr;
}

void enqueue(Queue& q, int value)
{
    Node* node = new Node;
    node->data = value;
    node->next = nullptr;
    if (isEmpty(q))
    {
        q.front = node;
        q.rear = node;
    }
    else
    {
        q.rear->next = node;
        q.rear = node;
    }
}

void dequeue(Queue& q)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста!\n";
        return;
    }
    Node* temp = q.front;
    q.front = q.front->next;
    if (q.front == nullptr)
        q.rear = nullptr;
    delete temp;
}

int peek(Queue q)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста!\n";
        return -1;
    }
    return q.front->data;
}

void print(Queue q)
{
    Node* temp = q.front;
    if (temp == nullptr)
        cout << "Очередь пуста";
    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int size(Queue q)
{
    int count = 0;
    Node* temp = q.front;
    while (temp != nullptr)
    {
        count++;
        temp = temp->next;
    }
    return count;
}

void pushFront(Queue& q, int value)
{
    Node* node = new Node;
    node->data = value;
    node->next = q.front;
    q.front = node;
    if (q.rear == nullptr)
        q.rear = node;
}

void pushBack(Queue& q, int value)
{
    enqueue(q, value);
}

void insertAt(Queue& q, int index, int value)
{
    int n = size(q);
    if (index < 0 || index > n)
    {
        cout << "Неверный индекс!\n";
        return;
    }
    if (index == 0)
    {
        pushFront(q, value);
        return;
    }
    if (index == n)
    {
        enqueue(q, value);
        return;
    }
    Node* temp = q.front;
    for (int i = 0; i < index - 1; i++)
        temp = temp->next;
    Node* node = new Node;
    node->data = value;
    node->next = temp->next;
    temp->next = node;
}

void insertBefore(Queue& q, int target, int value)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста!\n";
        return;
    }
    if (q.front->data == target)
    {
        pushFront(q, value);
        return;
    }
    Node* temp = q.front;
    while (temp->next != nullptr && temp->next->data != target)      
    {
        temp = temp->next;
    }
    if (temp->next == nullptr)
    {
        cout << "Элемент не найден!\n";
        return;
    }
    Node* node = new Node;
    node->data = value;
    node->next = temp->next;
    temp->next = node;
}

void insertAfter(Queue& q, int target, int value)
{
    Node* temp = q.front;
    while (temp != nullptr && temp->data != target)
        temp = temp->next;
    if (temp == nullptr)
    {
        cout << "Элемент не найден!\n";
        return;
    }
    Node* node = new Node;
    node->data = value;
    node->next = temp->next;
    temp->next = node;
    if (temp == q.rear)
        q.rear = node;
}

void removeAt(Queue& q, int index)
{
    if (index < 0 || index >= size(q))
    {
        cout << "Неверный индекс!\n";
        return;
    }
    if (index == 0)
    {
        dequeue(q);
        return;
    }
    Node* temp = q.front;
    for (int i = 0; i < index - 1; i++)
        temp = temp->next;
    Node* del = temp->next;
    temp->next = del->next;
    if (del == q.rear)
        q.rear = temp;
    delete del;
}

void removeK(Queue& q, int index, int k)
{
    for (int i = 0; i < k; i++) {
        if (index < size(q))
            removeAt(q, index);
    }
}

void insertK(Queue& q, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите элемент: ";
        cin >> value;
        insertAt(q, index + i, value);
    }
}

void insertionSort(Queue& q, bool ascending)
{
    Node* sorted = nullptr;
    Node* current = q.front;

    int step = 1;

    cout << "\nНачальное состояние очереди:\n";
    print(q);

    while (current != nullptr)
    {
        Node* next = current->next;

        // Если отсортированная часть пуста
        // или элемент должен стать первым
        if (sorted == nullptr ||
            (ascending ? current->data < sorted->data
                       : current->data > sorted->data))
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* temp = sorted;

            // Поиск места для вставки
            while (temp->next != nullptr &&
                (ascending ? temp->next->data <= current->data
                           : temp->next->data >= current->data))
            {
                temp = temp->next;
            }

            // Вставка элемента
            current->next = temp->next;
            temp->next = current;
        }

        // Вывод текущего шага
        cout << "\nШаг " << step
             << ". Вставляем элемент: "
             << current->data << endl;

        cout << "Отсортированная часть: ";

        Node* show = sorted;
        while (show != nullptr)
        {
            cout << show->data << " ";
            show = show->next;
        }
        cout << endl;

        current = next;
        step++;
    }

    // Восстановление указателей очереди
    q.front = sorted;
    q.rear = nullptr;

    Node* temp = q.front;

    while (temp != nullptr)
    {
        q.rear = temp;
        temp = temp->next;
    }

    cout << "\nИтоговая отсортированная очередь: ";
    print(q);
}

void clear(Queue& q)
{
    while (!isEmpty(q))
    {
        dequeue(q);
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");
    Queue q;
    init(q);
    cout << "СОЗДАНИЕ ОЧЕРЕДИ\n";
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    enqueue(q, 40);
    enqueue(q, 50);
    print(q);

    cout << "\nДОБАВЛЕНИЕ В НАЧАЛО\n";
    pushFront(q, 5);
    print(q);

    cout << "\nДОБАВЛЕНИЕ В КОНЕЦ\n";
    pushBack(q, 60);
    print(q);

    cout << "\nДОБАВЛЕНИЕ ПО ИНДЕКСУ\n";
    insertAt(q, 2, 15);
    print(q);

    cout << "\nДОБАВЛЕНИЕ ПЕРЕД ЭЛЕМЕНТОМ\n";
    insertBefore(q, 30, 25);
    print(q);

    cout << "\nДОБАВЛЕНИЕ ПОСЛЕ ЭЛЕМЕНТА\n";
    insertAfter(q, 30, 35);
    print(q);

    cout << "\nДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ\n";
    insertK(q, 2, 2);
    print(q);

    cout << "\nУДАЛЕНИЕ K ЭЛЕМЕНТОВ\n";
    removeK(q, 2, 2);
    print(q);

    cout << "\nСОРТИРОВКА ПО УБЫВАНИЮ\n";
    insertionSort(q, false);

    cout << "\nУДАЛЕНИЕ ОЧЕРЕДИ\n";
    clear(q);
    print(q);

    return 0;
}