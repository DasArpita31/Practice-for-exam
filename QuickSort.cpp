#include <iostream>
#include <stack>
using namespace std;

int partition(int arr[], int low, int high) {
    int pivot = arr[high];   // Last element as pivot
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int n) {
    stack<int> st;

    // Push initial low and high
    st.push(0);
    st.push(n - 1);

    while(!st.empty()) {
        int high = st.top(); st.pop();
        int low = st.top(); st.pop();

        int pi = partition(arr, low, high);

        // If left subarray exists
        if(pi - 1 > low) {
            st.push(low);
            st.push(pi - 1);
        }

        // If right subarray exists
        if(pi + 1 < high) {
            st.push(pi + 1);
            st.push(high);
        }
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    quickSort(arr, n);

    cout << "Sorted array: ";
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}