#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct PointerInfo {
    void* address;
    PointerInfo* next;
};

PointerInfo* g_staticSegment = nullptr;

void* NewPointer(size_t bytes) {
    void* ptr = malloc(bytes);
    if (!ptr) return nullptr;

    PointerInfo* info = new PointerInfo;
    info->address = ptr;
    info->next = g_staticSegment;
    g_staticSegment = info;
    return ptr;
}

void WritePointer(void* ptr, int value) {
    if (ptr) *((int*)ptr) = value;
}

int ReadPointer(void* ptr) {
    return ptr ? *((int*)ptr) : 0;
}

void SetPointer(void* dest, void* src) {
    if (dest && src) *((int*)dest) = *((int*)src);
}

void FreePointer(void* ptr) {
    if (!ptr) return;

    PointerInfo* current = g_staticSegment;
    PointerInfo* prev = nullptr;

    while (current) {
        if (current->address == ptr) {
            if (prev) prev->next = current->next;
            else g_staticSegment = current->next;

            free(ptr);
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    int n;
    cout << "Введите размер массивов n: ";
    cin >> n;

    int* A = (int*)NewPointer(n * sizeof(int));

    cout << "Массив A: ";
    long long product = 1;
    bool hasNegative = false;

    int* pA = A;
    for (int i = 0; i < n; i++) {
        int val = rand() % 21 - 10;
        WritePointer(pA, val);
        cout << val << " ";

        if (val < 0) {
            product *= val;
            hasNegative = true;
        }

        pA++;
    }

    if (hasNegative) {
        cout << "\nПроизведение отрицательных элементов: " << product << endl;
    }
    else {
        cout << "\nОтрицательных элементов нет." << endl;
    }

    int* B = (int*)NewPointer(n * sizeof(int));

    cout << "\nМассив B: ";
    int maxVal = -2147483648;

    int* pB = B;
    for (int i = 0; i < n; i++) {
        int val = rand() % 101;
        WritePointer(pB, val); 
        cout << val << " ";

        if (val > maxVal) maxVal = val;

        pB++;
    }

    cout << "\nМаксимальный элемент: " << maxVal << endl;

    FreePointer(A);
    FreePointer(B);

    return 0;
}