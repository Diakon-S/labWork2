#include <iostream>
#include <chrono>
#include <cmath>

using namespace std;
using namespace chrono;

const int arrSize = 100;
const int maxValue = 99;
const int minValue = -99;

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				swap(arr[j], arr[j + 1]);
			}
		}
	}
}

void shakerSort(int* arr, int n) {
    int left = 0, right = n - 1;
    while (left <= right) {
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
        }
        --right;

        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) swap(arr[i], arr[i - 1]);
        }
        ++left;
    }
}

void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void gnomeSort(int* arr, int n) {
    int i = 0;
    while (i < n) {
        if (i == 0 || arr[i - 1] <= arr[i]) {
            ++i;
        }
        else {
            swap(arr[i], arr[i - 1]);
            --i;
        }
    }
}

void quickSort(int* arr, int begin, int end) {
    if (begin >= end) return;

    int left = begin;
    int right = end;
    int mid = arr[(left + right) / 2];

    while (left <= right) {
        while (arr[left] < mid) left++;
        while (arr[right] > mid) right--;

        if (left <= right) {
            std::swap(arr[left], arr[right]);
            left++;
            right--;
        }
    }

    if (begin < right) quickSort(arr, begin, right);
    if (left < end) quickSort(arr, left, end);
}
void quickSortWrapper(int* arr, int n) {
    quickSort(arr, 0, n - 1);
}

int binarySearch(int* arr, int value, int start, int end) {
    if (end >= start) {
        int mid = start + (end - start) / 2;

        if (arr[mid] == value) {
            return mid;
        }

        if (arr[mid] > value) {
            return binarySearch(arr, value, start, mid - 1);
        }

        return binarySearch(arr, value, mid + 1, end);
    }

    return -1;
}

int linearSearch(int* arr, int n, int value) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}

void findMinMax(int* arr, int n, int& minTarget, int& maxTarget) {
    minTarget = arr[0];
    maxTarget = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxTarget) {
            maxTarget = arr[i];
        }
        if (arr[i] < minTarget) {
            minTarget = arr[i];
        }
    }
}

void swapTargets(int* arr, int index1, int index2) {
    swap(arr[index1], arr[index2]);
}

void generateArray(int* arr, int n, int minValue, int maxValue) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (maxValue - minValue + 1) + minValue;
    }
}

void copyArray(int* arr, int* newArr, int n) {
    for (int i = 0; i < n; i++) {
        newArr[i] = arr[i];
    }
}

void printArray(int* arr, int n) { 
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int median(int* arr, int n) {
    if (n % 2 != 0) {
        return (arr[n / 2]);
    }
    else {
        return ((arr[n / 2 - 1] + arr[n / 2]) / 2);
    }
}

int main() {
    setlocale(LC_ALL, "rus");
    srand(time(NULL));

    int array[arrSize];
    int copyArr[arrSize];

    int choice;
    bool arrCreated = false;
    bool arrSorted = false;

    do {
        cout << "1 - Создать массив" << endl;
        cout << "2 - Отсортировать массив" << endl;
        cout << "3 - Найти минимальное и максимальное значения" << endl;
        cout << "4 - Найти среднее значение" << endl;
        cout << "5 - Вывести количество элементов, которые меньше a" << endl;
        cout << "6 - Вывести количество элементов, которые больше b" << endl;
        cout << "7 - Найти число в массиве" << endl;
        cout << "8 - Поменять местами элементы массива" << endl;
        cout << "9 - ИДЗ 6: Разделить массив на два, отсортировать, вывести медианное значение" << endl;
        cout << "10 - Вывести массив" << endl;
        cout << "0 - Выход" << endl;
        cout << "Выберите пункт: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            generateArray(array, arrSize, minValue, maxValue);
            arrCreated = true;
            cout << "Массив создан.\n" << endl;
            break;
        }

        case 2: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            copyArray(array, copyArr, arrSize);
            auto start1 = high_resolution_clock::now();
            bubbleSort(copyArr, arrSize);
            auto end1 = high_resolution_clock::now();
            auto duration1 = duration_cast<nanoseconds>(end1 - start1).count();
            cout << "\nСортировка bubbleSort завершилась за " << duration1 << " наносекунд.\n";

            copyArray(array, copyArr, arrSize);
            auto start2 = high_resolution_clock::now();
            shakerSort(copyArr, arrSize);
            auto end2 = high_resolution_clock::now();
            auto duration2 = duration_cast<nanoseconds>(end2 - start2).count();
            cout << "\nСортировка shakerSort завершилась за " << duration2 << " наносекунд.\n";

            copyArray(array, copyArr, arrSize);
            auto start3 = high_resolution_clock::now();
            insertionSort(copyArr, arrSize);
            auto end3 = high_resolution_clock::now();
            auto duration3 = duration_cast<nanoseconds>(end3 - start3).count();
            cout << "\nСортировка insertionSort завершилась за " << duration3 << " наносекунд.\n";

            copyArray(array, copyArr, arrSize);
            auto start4 = high_resolution_clock::now();
            gnomeSort(copyArr, arrSize);
            auto end4 = high_resolution_clock::now();
            auto duration4 = duration_cast<nanoseconds>(end4 - start4).count();
            cout << "\nСортировка gnomeSort завершилась за " << duration4 << " наносекунд.\n";

            copyArray(array, copyArr, arrSize);
            auto start5 = high_resolution_clock::now();
            quickSortWrapper(copyArr, arrSize);
            auto end5 = high_resolution_clock::now();
            auto duration5 = duration_cast<nanoseconds>(end5 - start5).count();
            cout << "\nСортировка quicksort завершилась за " << duration5 << " наносекунд.\n";
            cout << " " << endl;

            arrSorted = true;

            break;
        }

        case 3: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int minTarget, maxTarget;

            auto start6 = high_resolution_clock::now();
            findMinMax(array, arrSize, minTarget, maxTarget);
            cout << "\nМинимальное число: " << minTarget << endl;
            cout << "Максимальное число : " << maxTarget << endl;
            auto end6 = high_resolution_clock::now();
            auto duration6 = duration_cast<nanoseconds>(end6 - start6).count();
            cout << "\nПоиск в неотсортированном массиве завершился за " << duration6 << " наносекунд.\n";

            auto start7 = high_resolution_clock::now();
            findMinMax(copyArr, arrSize, minTarget, maxTarget);
            auto end7 = high_resolution_clock::now();
            auto duration7 = duration_cast<nanoseconds>(end7 - start7).count();
            cout << "\nПоиск в отсортированном массиве завершился за " << duration7 << " наносекунд.\n" << endl;
            break;
        }

        case 4: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int minTarget, maxTarget;

            auto start8 = high_resolution_clock::now();
            findMinMax(array, arrSize, minTarget, maxTarget);
            int average = round((minTarget + maxTarget) / 2);
            cout << "\nСреднее значение: " << average << endl;
            int counter = 0;
            cout << "Индексы, на которых находятся совпадающие значения: ";
            for (int i = 0; i < arrSize; i++) {
                if (array[i] == average) {
                    counter++;
                    cout << i << ' ';
                }
            }
            cout << "\nВсего элементов, совпадающих со средним значением: " << counter << endl;
            auto end8 = high_resolution_clock::now();
            auto duration8 = duration_cast<nanoseconds>(end8 - start8).count();
            cout << "Поиск в неотсортированном массиве завершился за " << duration8 << " наносекунд.\n" << endl;

            auto start9 = high_resolution_clock::now();
            findMinMax(copyArr, arrSize, minTarget, maxTarget);
            int averageInSort = round((minTarget + maxTarget) / 2);
            int counterInSort = 0;
            cout << "Индексы, на которых находятся совпадающие значения: ";
            for (int i = 0; i < arrSize; i++) {
                if (copyArr[i] == averageInSort) {
                    counterInSort++;
                    cout << i << ' ';
                }
            }
            cout << "\nВсего элементов, совпадающих со средним значением: " << counterInSort << endl;
            auto end9 = high_resolution_clock::now();
            auto duration9 = duration_cast<nanoseconds>(end9 - start9).count();
            cout << "Поиск в отсортированном массиве завершился за " << duration9 << " наносекунд.\n" << endl;
            break;
        }

        case 5: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int a, aCounter = 0;
            cout << "Введите число a: ";
            cin >> a;

            for (int i = 0; i < arrSize; i++) {
                if (copyArr[i] < a) {
                    aCounter++;
                }
            }
            cout << "Количество элементов, которые меньше числа a: " << aCounter << "\n" << endl;
            break;
        }

        case 6: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int b, bCounter = 0;
            cout << "Введите число b: ";
            cin >> b;

            for (int i = 0; i < arrSize; i++) {
                if (copyArr[i] > b) {
                    bCounter++;
                }
            }
            cout << "Количество элементов, которые больше числа b: " << bCounter << "\n" << endl;
            break;
        }

        case 7: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int value;
            cout << "Введите число для поиска: ";
            cin >> value;
            cout << endl;

            auto start10 = high_resolution_clock::now();
            int bResult = binarySearch(copyArr, value, 0, arrSize - 1);
            if (bResult != -1) {
                cout << "Элемент найден в позиции: " << bResult << endl;
            } else {
                cout << "Элемент не найден." << endl;
            }
            auto end10 = high_resolution_clock::now();
            auto duration10 = duration_cast<nanoseconds>(end10 - start10).count();
            cout << "Бинарный поиск завершился за " << duration10 << " наносекунд.\n" << endl;

            auto start11 = high_resolution_clock::now();
            int lResult = linearSearch(copyArr, arrSize, value);
            if (lResult != -1) {
                cout << "Элемент найден в позиции: " << lResult << endl;
            }
            else {
                cout << "Элемент не найден." << endl;
            }
            auto end11 = high_resolution_clock::now();
            auto duration11 = duration_cast<nanoseconds>(end11 - start11).count();
            cout << "Линейный поиск завершился за " << duration11 << " наносекунд.\n" << endl;
            break;
        }

        case 8: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            if (arrSorted == false) {
                cout << "Для начала отсортируйте массив.\n" << endl;
                break;
            }

            int index1, index2;
            cout << "Введите 2 индекса элементов: ";
            cin >> index1 >> index2;
            
            auto start12 = high_resolution_clock::now();
            swapTargets(copyArr, index1, index2);
            auto end12 = high_resolution_clock::now();
            auto duration12 = duration_cast<nanoseconds>(end12 - start12).count();
            cout << "Процесс завершился за " << duration12 << " наносекунд.\n" << endl;
            break;
        }

        case 9: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            int evenArr[(arrSize+1)/2], unevenArr[arrSize/2];

            for (int i = 0, j = 0; j < arrSize; i ++, j += 2) {
                evenArr[i] = array[j];
                unevenArr[i] = array[j + 1];
            }

            cout << "\nМассив с четными элементами:" << endl;
            printArray(evenArr, (arrSize + 1) / 2);

            cout << "Массив с нечетными элементами:" << endl;
            printArray(unevenArr, arrSize / 2);

            quickSortWrapper(evenArr, (arrSize + 1) / 2);
            quickSortWrapper(unevenArr, arrSize / 2);
            
            cout << "\nОтсортированный массив с четными элементами:" << endl;
            printArray(evenArr, (arrSize + 1) / 2);
            cout << "Медианное значениe: " << median(evenArr,(arrSize+1)/2) << '\n' << endl;

            cout << "Отсортированный массив с нечетными элементами:" << endl;
            printArray(unevenArr, arrSize / 2);
            cout << "\nМедианное значениe: " << median(unevenArr, (arrSize / 2)) << "\n" << endl;
            break;
        }

        case 10: {
            if (arrCreated == false) {
                cout << "Для начала создайте массив.\n" << endl;
                break;
            }

            cout << "\nИсходный массив:" << endl;
            printArray(array, arrSize);

            if (arrSorted == false) {
                cout << "Для отображения нового массива, отсортируйте исходный.\n" << endl;
                break;
            } else {
                cout << "\nНовый массив:" << endl;
                printArray(copyArr, arrSize);
                cout << endl;
                break;
            }
        }

        case 0: {
            cout << "Выход из программы." << endl;
            break;
        }

        default:
            cout << "Неверный выбор! Введите пункт от 0 до 10.\n" << endl;
        }
    } while (choice != 0);
    return 0;
}