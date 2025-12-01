#include <iostream>
#include <vector>
using namespace std;

vector<int> arr;
int n;

void readArray() {
    cout << "Enter number of elements: ";
    cin >> n;
    arr.resize(n);
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
}

void printArray() {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void insertionSort() {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void bubbleSort() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void merge(int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(l, m);
        mergeSort(m + 1, r);
        merge(l, m, r);
    }
}

int partition(int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

int binarySearch(int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int fibonacciSearch(int key) {
    int fib2 = 0, fib1 = 1, fib = fib2 + fib1;
    while (fib < n) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    int offset = -1;
    while (fib > 1) {
        int i = min(offset + fib2, n - 1);
        if (arr[i] < key) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        } else if (arr[i] > key) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        } else {
            return i;
        }
    }

    if (fib1 && arr[offset + 1] == key)
        return offset + 1;

    return -1;
}

int main() {
    int choice, sub, key, result;

    do {
        cout << "\nMenu:\n";
        cout << "1. Read Array\n";
        cout << "2. Insertion / Bubble Sort\n";
        cout << "3. Merge / Quick Sort\n";
        cout << "4. Binary / Fibonacci Search\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            readArray();
            break;

        case 2:
            cout << "1. Insertion Sort\n2. Bubble Sort\nEnter choice: ";
            cin >> sub;
            switch (sub) {
            case 1:
                insertionSort();
                cout << "Sorted using Insertion Sort:\n";
                printArray();
                break;
            case 2:
                bubbleSort();
                cout << "Sorted using Bubble Sort:\n";
                printArray();
                break;
            default:
                cout << "Invalid option.\n";
            }
            break;

        case 3:
            cout << "1. Merge Sort\n2. Quick Sort\nEnter choice: ";
            cin >> sub;
            switch (sub) {
            case 1:
                mergeSort(0, n - 1);
                cout << "Sorted using Merge Sort:\n";
                printArray();
                break;
            case 2:
                quickSort(0, n - 1);
                cout << "Sorted using Quick Sort:\n";
                printArray();
                break;
            default:
                cout << "Invalid option.\n";
            }
            break;

        case 4:
            cout << "Enter value to search: ";
            cin >> key;
            cout << "1. Binary Search\n2. Fibonacci Search\nEnter choice: ";
            cin >> sub;
            switch (sub) {
            case 1:
                result = binarySearch(key);
                break;
            case 2:
                result = fibonacciSearch(key);
                break;
            default:
                cout << "Invalid option.\n";
                result = -1;
            }

            if (result != -1)
                cout << "Found at index " << result << endl;
            else
                cout << "Not found.\n";
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid main choice.\n";
        }
    } while (choice != 5);

    return 0;
}
