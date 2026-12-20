#include <iostream>
#include <Windows.h>

int getRandomNumber(int min, int max) 
{
    static unsigned int seed = 123456789;
    seed = seed * 1103515245 + 12345;
    return min + (seed / 65536) % (max - min + 1);
}

// 1. Функция выделения динамической памяти
void allocateMemory(int*& ptr, int size) 
{
    ptr = new int[size];
}

// 2. Функция заполнения динамического массива случайными числами
void fillRandom(int* ptr, int size) 
{
    for (int i = 0; i < size; ++i) 
    {
        ptr[i] = getRandomNumber(1, 100);
    }
}

// 3. Функция печати динамического массива
void printArray(const int* ptr, int size) 
{
    if (ptr == nullptr || size <= 0) 
    {
        std::cout << "[Массив пуст / память не выделена]\n";
        return;
    }
    for (int i = 0; i < size; ++i) 
    {
        std::cout << ptr[i] << " ";
    }
    std::cout << "\n";
}

// 4. Функция удаления динамического массива
void deleteArray(int*& ptr) 
{
    delete[] ptr;
    ptr = nullptr;
}

// 5. Функция добавления элемента в конец массива
void addElementToEnd(int*& ptr, int& size, int element) 
{
    int* newPtr = new int[size + 1];
    for (int i = 0; i < size; ++i) 
    {
        newPtr[i] = ptr[i];
    }
    newPtr[size] = element;

    delete[] ptr;
    ptr = newPtr;
    size++;
}

// 6. Функция вставки элемента по указанному индексу
void insertAtIndex(int*& ptr, int& size, int index, int element) 
{
    if (index < 0 || index > size) 
    {
        std::cout << "Ошибка: индекс " << index << " вне допустимого диапазона!\n";
        return;
    }
    int* newPtr = new int[size + 1];

    for (int i = 0; i < index; ++i) 
    {
        newPtr[i] = ptr[i];
    }
    newPtr[index] = element;

    for (int i = index; i < size; ++i) 
    {
        newPtr[i + 1] = ptr[i];
    }

    delete[] ptr;
    ptr = newPtr;
    size++;
}

// 7. Функция удаления элемента по указанному индексу
void deleteAtIndex(int*& ptr, int& size, int index) 
{
    if (index < 0 || index >= size) 
    {
        std::cout << "Ошибка: индекс " << index << " вне допустимого диапазона!\n";
        return;
    }
    if (size == 1) 
    {
        delete[] ptr;
        ptr = nullptr;
        size = 0;
        return;
    }

    int* newPtr = new int[size - 1];

    for (int i = 0; i < index; ++i) 
    {
        newPtr[i] = ptr[i];
    }

    for (int i = index + 1; i < size; ++i) 
    {
        newPtr[i - 1] = ptr[i];
    }

    delete[] ptr;
    ptr = newPtr;
    size--;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int size = 5;
    int* ptr = nullptr;

    std::cout << "=== 1. Выделение памяти и заполнение (size = 5) ===\n";
    allocateMemory(ptr, size);
    fillRandom(ptr, size);
    printArray(ptr, size);

    std::cout << "\n=== 2. Добавление элемента 777 в конец массива ===\n";
    addElementToEnd(ptr, size, 777);
    printArray(ptr, size);

    std::cout << "\n=== 3. Вставка элемента 555 по индексу 2 ===\n";
    insertAtIndex(ptr, size, 2, 555);
    printArray(ptr, size);

    std::cout << "\n=== 4. Удаление элемента по индексу 0 ===\n";
    deleteAtIndex(ptr, size, 0);
    printArray(ptr, size);

    std::cout << "\n=== 5. Освобождение памяти ===\n";
    deleteArray(ptr);
    printArray(ptr, size);

    return 0;
}