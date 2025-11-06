#include <iostream>
#include <ctime>
#include <cmath>
using namespace std;
const int MIN_RUN = 32;

struct DynamicArray
{
    int* elements;
    int size;
    int capacity;
};

struct Run {
    int start;
    int length;
};

struct Stack {
    Run* items;
    int top;
    int capacity;
};

void init_stack(Stack& stack, int capacity) {
    stack.capacity = capacity;
    stack.top = -1;
    stack.items = new Run[capacity];
}

void push_stack(Stack& stack, Run run) {
    if (stack.top < stack.capacity - 1) {
        stack.items[++stack.top] = run;
    }
}

Run pop_stack(Stack& stack) {
    if (stack.top >= 0) {
        return stack.items[stack.top--];
    }
    return Run{ -1, -1 };
}

Run peek_stack(Stack& stack, int index) {
    if (stack.top >= index) {
        return stack.items[stack.top - index];
    }
    return Run{ -1, -1 };
}

void clear_stack(Stack& stack) {
    delete[] stack.items;
    stack.items = nullptr;
    stack.top = -1;
    stack.capacity = 0;
}

void init_array(DynamicArray& arr) {
    arr.capacity = 10;
    arr.size = 0;
    arr.elements = new int[arr.capacity];
}

void push_back_array(DynamicArray& arr, int value) {
    if (arr.size >= arr.capacity) {
        int new_capacity = arr.capacity * 2;
        int* new_elements = new int[new_capacity];

        for (int i = 0; i < arr.size; i++) {
            new_elements[i] = arr.elements[i];
        }

        delete[] arr.elements;
        arr.elements = new_elements;
        arr.capacity = new_capacity;
    }

    arr.elements[arr.size] = value;
    arr.size++;
}

void print_array(DynamicArray& arr) {
    if (arr.size == 0) {
        cout << "Массив пуст" << endl;
        return;
    }
    for (int i = 0; i < arr.size; i++) {
        cout << arr.elements[i] << " ";
    }
    cout << endl;
}

void delete_from_array_by_position(DynamicArray& arr, int where) {
    if (where >= arr.size || where < 0) {
        cout << "Нет такого индекса." << endl;
        return;
    }

    for (int i = where; i < arr.size - 1; i++) {
        arr.elements[i] = arr.elements[i + 1];
    }
    arr.size--;
}

void insert_in_array(DynamicArray& arr, int where, int value) {
    if (where > arr.size || where < 0) {
        cout << "Нет такого места." << endl;
        return;
    }

    if (arr.size >= arr.capacity) {
        int new_capacity = arr.capacity * 2;
        int* new_elements = new int[new_capacity];

        for (int i = 0; i < where; i++) {
            new_elements[i] = arr.elements[i];
        }

        new_elements[where] = value;

        for (int i = where; i < arr.size; i++) {
            new_elements[i + 1] = arr.elements[i];
        }

        delete[] arr.elements;
        arr.elements = new_elements;
        arr.capacity = new_capacity;
    }
    else {
        for (int i = arr.size; i > where; i--) {
            arr.elements[i] = arr.elements[i - 1];
        }
        arr.elements[where] = value;
    }
    arr.size++;
}

void change_in_array(DynamicArray& arr, int index1, int index2) {
    if (index1 < 0 || index1 >= arr.size || index2 < 0 || index2 >= arr.size) {
        cout << "Неверные индексы!" << endl;
        return;
    }
    int temp = arr.elements[index1];
    arr.elements[index1] = arr.elements[index2];
    arr.elements[index2] = temp;
}

void clear_array(DynamicArray& arr) {
    delete[] arr.elements;
    arr.elements = nullptr;
    arr.size = 0;
    arr.capacity = 0;
}

int get_size(DynamicArray& arr) {
    return arr.size;
}
int calculate_minrun(int n) {
    int r = 0;
    while (n >= 64) {
        r |= n & 1;
        n >>= 1;
    }
    return n + r;
}

void insertion_sort(DynamicArray& arr, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        int key = arr.elements[i];
        int j = i - 1;
        while (j >= left && arr.elements[j] > key) {
            arr.elements[j + 1] = arr.elements[j];
            j--;
        }
        arr.elements[j + 1] = key;
    }
}
void reverse_subarray(DynamicArray& arr, int left, int right) {
    while (left < right) {
        swap(arr.elements[left], arr.elements[right]);
        left++;
        right--;
    }
}

int gallop_search(DynamicArray& arr, int key, int low, int high, bool find_max) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (find_max) {
            if (arr.elements[mid] <= key) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
        else {
            if (arr.elements[mid] < key) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
    }
    return low;
}
void merge_with_gallop(DynamicArray& arr, int start1, int len1, int start2, int len2) {
    int total_len = len1 + len2;
    int* temp = new int[total_len];

    int i = start1, j = start2, k = 0;
    const int GALLOP_THRESHOLD = 7;

    while (i < start1 + len1 && j < start2 + len2) {
        int count_left = 0;
        int count_right = 0;
        while (i < start1 + len1 && j < start2 + len2 &&
            count_left < GALLOP_THRESHOLD && count_right < GALLOP_THRESHOLD) {
            if (arr.elements[i] <= arr.elements[j]) {
                temp[k++] = arr.elements[i++];
                count_left++;
                count_right = 0;
            }
            else {
                temp[k++] = arr.elements[j++];
                count_right++;
                count_left = 0;
            }
        }

        if (count_left >= GALLOP_THRESHOLD && i < start1 + len1 && j < start2 + len2) {
            int key = arr.elements[j];
            int gallop_end = gallop_search(arr, key, i, start1 + len1 - 1, false);

            while (i < gallop_end) {
                temp[k++] = arr.elements[i++];
            }

            if (j < start2 + len2) {
                temp[k++] = arr.elements[j++];
            }
        }

        if (count_right >= GALLOP_THRESHOLD && i < start1 + len1 && j < start2 + len2) {
            int key = arr.elements[i];
            int gallop_end = gallop_search(arr, key, j, start2 + len2 - 1, true);

            while (j < gallop_end) {
                temp[k++] = arr.elements[j++];
            }

            if (i < start1 + len1) {
                temp[k++] = arr.elements[i++];
            }
        }
    }
    while (i < start1 + len1) {
        temp[k++] = arr.elements[i++];
    }
    while (j < start2 + len2) {
        temp[k++] = arr.elements[j++];
    }
    for (int m = 0; m < total_len; m++) {
        arr.elements[start1 + m] = temp[m];
    }

    delete[] temp;
}

void merge_condition(Stack& stack, DynamicArray& arr) {
    while (stack.top >= 1) {
        Run X = peek_stack(stack, 0);
        Run Y = peek_stack(stack, 1);
        Run Z = (stack.top >= 2) ? peek_stack(stack, 2) : Run{ -1, -1 };

        bool should_merge = false;

        if (Y.length <= X.length) {
            should_merge = true;
        }
        else if (Z.length != -1 && Z.length <= X.length + Y.length) {
            should_merge = true;
            if (X.length < Z.length) {
                Run temp = pop_stack(stack);
                push_stack(stack, Y);
                push_stack(stack, temp);
            }
        }
        else {
            break;
        }

        if (should_merge) {
            Run run1 = pop_stack(stack);
            Run run2 = pop_stack(stack);

            merge_with_gallop(arr, run2.start, run2.length, run1.start, run1.length);

            Run merged_run;
            merged_run.start = run2.start;
            merged_run.length = run2.length + run1.length;
            push_stack(stack, merged_run);
        }
    }
}

int find_and_process_run(DynamicArray& arr, int start, int minrun) {
    int n = arr.size;
    if (start >= n) return 0;

    int end = start;

    if (end < n - 1) {
        bool increasing = arr.elements[end] <= arr.elements[end + 1];

        while (end < n - 1) {
            if ((increasing && arr.elements[end] <= arr.elements[end + 1]) ||
                (!increasing && arr.elements[end] >= arr.elements[end + 1])) {
                end++;
            }
            else {
                break;
            }
        }

        if (!increasing) {
            reverse_subarray(arr, start, end);
        }
    }

    int run_length = end - start + 1;

    if (run_length < minrun) {
        run_length = min(minrun, n - start);
    }

    insertion_sort(arr, start, start + run_length - 1);

    return run_length;
}

void timsort(DynamicArray& arr) {
    if (arr.size <= 1) return;

    int n = arr.size;
    int minrun = calculate_minrun(n);

    Stack stack;
    init_stack(stack, (n / minrun) + 10);

    int i = 0;
    while (i < n) {
        int run_length = find_and_process_run(arr, i, minrun);

        Run current_run;
        current_run.start = i;
        current_run.length = run_length;
        push_stack(stack, current_run);

        merge_condition(stack, arr);

        i += run_length;
    }

    while (stack.top > 0) {
        Run run1 = pop_stack(stack);
        Run run2 = pop_stack(stack);

        merge_with_gallop(arr, run2.start, run2.length, run1.start, run1.length);

        Run merged_run;
        merged_run.start = run2.start;
        merged_run.length = run2.length + run1.length;
        push_stack(stack, merged_run);
    }

    clear_stack(stack);
}

// Меню
void display_menu() {
    cout << "Лабораторная работа 2" << endl;
    cout << "1) Создать массив" << endl;
    cout << "2) Добавить элемент" << endl;
    cout << "3) Удалить элемент" << endl;
    cout << "4) Поменять элементы местами" << endl;
    cout << "5) Отсортировать Timsort" << endl;
    cout << "6) Вывести массив" << endl;
    cout << "7) Размер массива" << endl;
    cout << "8) Выход" << endl;
    cout << "Выберите: ";
}

void display_creation_menu() {
    cout << "\nСоздание массива:" << endl;
    cout << "1) Заполнить случайными числами" << endl;
    cout << "2) Ввести вручную" << endl;
    cout << "Выберите: ";
}

int main() {
    srand(time(0));
    setlocale(0, "");

    DynamicArray Arr;
    init_array(Arr);
    int choice;

    while (true) {
        display_menu();
        cin >> choice;

        switch (choice) {
        case 1: {
            clear_array(Arr);
            init_array(Arr);
            display_creation_menu();
            int method;
            cin >> method;

            cout << "Введите размер массива: ";
            int size;
            cin >> size;

            if (method == 1) {
                cout << "Генерация случайных чисел..." << endl;
                for (int i = 0; i < size; i++) {
                    int val = rand() % 1000 + 1;
                    push_back_array(Arr, val);
                }
            }
            else {
                cout << "Введите " << size << " элементов:" << endl;
                for (int i = 0; i < size; i++) {
                    int val;
                    cin >> val;
                    push_back_array(Arr, val);
                }
            }
            cout << "Массив создан: ";
            print_array(Arr);
            break;
        }

        case 2: {
            if (Arr.size == 0) {
                cout << "Массив пуст! Сначала создайте массив." << endl;
                break;
            }
            cout << "Введите индекс для вставки (0-" << Arr.size << "): ";
            int where;
            cin >> where;
            cout << "Введите значение: ";
            int value;
            cin >> value;
            insert_in_array(Arr, where, value);
            cout << "Элемент добавлен: ";
            print_array(Arr);
            break;
        }

        case 3: {
            if (Arr.size == 0) {
                cout << "Массив пуст!" << endl;
                break;
            }
            cout << "Введите индекс для удаления (0-" << Arr.size - 1 << "): ";
            int where;
            cin >> where;
            delete_from_array_by_position(Arr, where);
            cout << "Элемент удален: ";
            print_array(Arr);
            break;
        }

        case 4: {
            if (Arr.size == 0) {
                cout << "Массив пуст!" << endl;
                break;
            }
            cout << "Введите первый индекс (0-" << Arr.size - 1 << "): ";
            int idx1, idx2;
            cin >> idx1;
            cout << "Введите второй индекс (0-" << Arr.size - 1 << "): ";
            cin >> idx2;
            change_in_array(Arr, idx1, idx2);
            cout << "Элементы поменяны: ";
            print_array(Arr);
            break;
        }

        case 5: {
            if (Arr.size == 0) {
                cout << "Массив пуст!" << endl;
            }
            else {
                cout << "Исходный массив: ";
                print_array(Arr);
                timsort(Arr);
                cout << "Отсортированный массив: ";
                print_array(Arr);
            }
            break;
        }

        case 6: {
            cout << "Текущий массив: ";
            print_array(Arr);
            break;
        }

        case 7: {
            cout << "Размер массива: " << get_size(Arr) << endl;
            break;
        }
        case 8: {
            cout << "Выход!!" << endl;
            break;
        }

        default:
            cout << "Неверный выбор!" << endl;
        }

        cout << "\nНажмите Enter для продолжения...";
        cin.ignore();
        cin.get();
    }

    clear_array(Arr);
    cout << "Программа завершена." << endl;
    return 0;
}