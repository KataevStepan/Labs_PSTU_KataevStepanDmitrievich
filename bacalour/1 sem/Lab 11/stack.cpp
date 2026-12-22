#include <iostream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

struct Stack
{
    Node* top;
};

void init(Stack& s)
{
    s.top = nullptr;
}

bool isEmpty(Stack s)
{
    return s.top == nullptr;
}

void push(Stack& s, int value)
{
    Node* node = new Node;
    node->data = value;
    node->next = s.top;
    s.top = node;
}

void pop(Stack& s)
{
    if (isEmpty(s))
    {
        cout << "Стек пуст!\n";
        return;
    }
    Node* temp = s.top;
    s.top = s.top->next;
    delete temp;
}

int peek(Stack s)
{
    if (isEmpty(s))
    {
        cout << "Стек пуст!\n";
        return -1;
    }
    return s.top->data;
}

void print(Stack s)
{
    Node* temp = s.top;
    if (temp == nullptr)
    {
        cout << "Стек пуст";
    }
    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int size(Stack s)
{
    int count = 0;
    Node* temp = s.top;
    while (temp != nullptr)
    {
        count++;
        temp = temp->next;
    }
    return count;
}

void pushFront(Stack& s, int value)
{
    push(s, value);
}

// Добавление в конец (основание)
void pushBack(Stack& s, int value)
{
    Stack temp;
    init(temp);
    while (!isEmpty(s))
    {
        push(temp, peek(s));
        pop(s);
    }
    push(s, value);
    while (!isEmpty(temp))
    {
        push(s, peek(temp));
        pop(temp);
    }
}

void insertAt(Stack& s, int index, int value)
{
    int n = size(s);
    if (index < 0 || index > n)
    {
        cout << "Неверный индекс!\n";
        return;
    }
    Stack temp;
    init(temp);
    for (int i = 0; i < index; i++)
    {
        push(temp, peek(s));
        pop(s);
    }
    push(s, value);
    while (!isEmpty(temp))
    {
        push(s, peek(temp));
        pop(temp);
    }
}

void insertBefore(Stack& s, int target, int value)
{
    Stack temp;
    init(temp);
    bool found = false;
    while (!isEmpty(s))
    {
        int x = peek(s);
        pop(s);
        if (x == target && !found)
        {
            push(temp, x);
            push(temp, value);
            found = true;
        }
        else
        {
            push(temp, x);
        }
    }
    while (!isEmpty(temp))
    {
        push(s, peek(temp));
        pop(temp);
    }
    if (!found)
        cout << "Элемент не найден!\n";
}

void insertAfter(Stack& s, int target, int value)
{
    Stack temp;
    init(temp);
    bool found = false;
    while (!isEmpty(s))
    {
        int x = peek(s);
        pop(s);
        push(temp, x);
        if (x == target && !found)
        {
            push(temp, value);
            found = true;
        }
    }
    while (!isEmpty(temp))
    {
        push(s, peek(temp));
        pop(temp);
    }
    if (!found)
        cout << "Элемент не найден!\n";
}

void removeAt(Stack& s, int index)
{
    if (index < 0 || index >= size(s))
    {
        cout << "Неверный индекс!\n";
        return;
    }
    Stack temp;
    init(temp);
    for (int i = 0; i < index; i++)
    {
        push(temp, peek(s));
        pop(s);
    }
    pop(s);
    while (!isEmpty(temp))
    {
        push(s, peek(temp));
        pop(temp);
    }
}

void removeK(Stack& s, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        if (index < size(s))
            removeAt(s, index);
    }
}

void insertK(Stack& s, int index, int k)
{
    for (int i = 0; i < k; i++)
    {
        int value;
        cout << "Введите элемент: ";
        cin >> value;
        insertAt(s, index + i, value);
    }
}

void insertionSort(Stack& s, bool ascending)
{
    Stack sorted;
    init(sorted);

    int step = 1;

    cout << "\nНачальное состояние стека:\n";
    print(s);

    while (!isEmpty(s))
    {
        int value = peek(s);
        pop(s);

        Stack temp;
        init(temp);

        // Поиск места для вставки элемента
        while (!isEmpty(sorted) &&
            (ascending ? peek(sorted) > value : peek(sorted) < value))
        {
            push(temp, peek(sorted));
            pop(sorted);
        }

        // Вставка элемента в отсортированную часть
        push(sorted, value);

        // Восстановление временно перемещённых элементов
        while (!isEmpty(temp))
        {
            push(sorted, peek(temp));
            pop(temp);
        }

        cout << "\nШаг " << step << ". Вставляем элемент: "
             << value << endl;

        cout << "Состояние стека: ";
        print(sorted);

        step++;
    }

    // Возвращаем отсортированные элементы в исходный стек
    while (!isEmpty(sorted))
    {
        push(s, peek(sorted));
        pop(sorted);
    }

    cout << "\nИтоговый отсортированный стек: ";
    print(s);
}

void clear(Stack& s)
{
    while (!isEmpty(s))
    {
        pop(s);
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");
    Stack s;
    init(s);
    cout << "СОЗДАНИЕ СТЕКА\n";
    push(s, 10);
    push(s, 20);
    push(s, 30);
    push(s, 40);
    push(s, 50);
    print(s);

    cout << "\nДОБАВЛЕНИЕ В НАЧАЛО\n";
    pushFront(s, 5);
    print(s);

    cout << "\nДОБАВЛЕНИЕ В КОНЕЦ\n";
    pushBack(s, 60);
    print(s);

    cout << "\nДОБАВЛЕНИЕ ПО ИНДЕКСУ\n";
    insertAt(s, 2, 15);
    print(s);

    cout << "\nДОБАВЛЕНИЕ ПЕРЕД ЭЛЕМЕНТОМ\n";
    insertBefore(s, 30, 25);
    print(s);

    cout << "\nДОБАВЛЕНИЕ ПОСЛЕ ЭЛЕМЕНТА\n";
    insertAfter(s, 30, 35);
    print(s);

    cout << "\nДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ\n";
    insertK(s, 2, 2);
    print(s);

    cout << "\nУДАЛЕНИЕ K ЭЛЕМЕНТОВ\n";
    removeK(s, 2, 2);
    print(s);

    cout << "\nСОРТИРОВКА ПО УБЫВАНИЮ\n";
    insertionSort(s, false);

    cout << "\nУДАЛЕНИЕ СТЕКА\n";
    clear(s);
    print(s);

    return 0;
}