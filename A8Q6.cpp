#include <iostream>
using namespace std;

class PriorityQueue {
public:
    int arr[100];
    int size;

    PriorityQueue() {
        size = 0;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (arr[parent] < arr[i]) {
                swap(arr[parent], arr[i]);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        int left = 2*i + 1;
        int right = 2*i + 2;
        int largest = i;

        if (left < size && arr[left] > arr[largest]) largest = left;
        if (right < size && arr[right] > arr[largest]) largest = right;

        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapifyDown(largest);
        }
    }

    void push(int val) {
        arr[size] = val;
        heapifyUp(size);
        size++;
    }

    int top() {
        if (size == 0) return -1;
        return arr[0];
    }

    void pop() {
        if (size == 0) return;
        arr[0] = arr[size - 1];
        size--;
        heapifyDown(0);
    }

    bool empty() {
        return size == 0;
    }
};

int main() {
    PriorityQueue pq;

    pq.push(30);
    pq.push(10);
    pq.push(50);
    pq.push(40);
    pq.push(5);

    cout << "Top: " << pq.top() << endl;

    pq.pop();
    cout << "Top after pop: " << pq.top() << endl;

    cout << "Remaining elements: ";
    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }

    return 0;
}
