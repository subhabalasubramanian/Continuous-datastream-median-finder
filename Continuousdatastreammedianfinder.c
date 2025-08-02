#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEAP_SIZE 1000

// Max Heap for lower half
int maxHeap[MAX_HEAP_SIZE];
int maxSize = 0;

// Min Heap for upper half
int minHeap[MAX_HEAP_SIZE];
int minSize = 0;

// To store medians and inserted values
double medians[MAX_HEAP_SIZE];
int insertedValues[MAX_HEAP_SIZE];
int count = 0;

// Swap utility
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Max Heapify Up
void maxHeapifyUp(int index) {
    while (index > 0 && maxHeap[index] > maxHeap[(index - 1) / 2]) {
        swap(&maxHeap[index], &maxHeap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Min Heapify Up
void minHeapifyUp(int index) {
    while (index > 0 && minHeap[index] < minHeap[(index - 1) / 2]) {
        swap(&minHeap[index], &minHeap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Max Heapify Down
void maxHeapifyDown(int index) {
    int largest = index, left = 2 * index + 1, right = 2 * index + 2;

    if (left < maxSize && maxHeap[left] > maxHeap[largest])
        largest = left;
    if (right < maxSize && maxHeap[right] > maxHeap[largest])
        largest = right;

    if (largest != index) {
        swap(&maxHeap[index], &maxHeap[largest]);
        maxHeapifyDown(largest);
    }
}

// Min Heapify Down
void minHeapifyDown(int index) {
    int smallest = index, left = 2 * index + 1, right = 2 * index + 2;

    if (left < minSize && minHeap[left] < minHeap[smallest])
        smallest = left;
    if (right < minSize && minHeap[right] < minHeap[smallest])
        smallest = right;

    if (smallest != index) {
        swap(&minHeap[index], &minHeap[smallest]);
        minHeapifyDown(smallest);
    }
}

// Insert into max heap
void insertMaxHeap(int value) {
    maxHeap[maxSize] = value;
    maxHeapifyUp(maxSize);
    maxSize++;
}

// Insert into min heap
void insertMinHeap(int value) {
    minHeap[minSize] = value;
    minHeapifyUp(minSize);
    minSize++;
}

// Extract root from max heap
int extractMaxHeap() {
    int top = maxHeap[0];
    maxHeap[0] = maxHeap[--maxSize];
    maxHeapifyDown(0);
    return top;
}

// Extract root from min heap
int extractMinHeap() {
    int top = minHeap[0];
    minHeap[0] = minHeap[--minSize];
    minHeapifyDown(0);
    return top;
}

// Get root of max heap
int getMaxHeapTop() {
    return maxSize > 0 ? maxHeap[0] : 0;
}

// Get root of min heap
int getMinHeapTop() {
    return minSize > 0 ? minHeap[0] : 0;
}

// Rebalance heaps to ensure size difference <= 1
void rebalanceHeaps() {
    if (maxSize > minSize + 1) {
        insertMinHeap(extractMaxHeap());
    } else if (minSize > maxSize + 1) {
        insertMaxHeap(extractMinHeap());
    }
}

// Calculate current median
double getMedian() {
    if (maxSize > minSize)
        return getMaxHeapTop();
    else if (minSize > maxSize)
        return getMinHeapTop();
    else
        return (getMaxHeapTop() + getMinHeapTop()) / 2.0;
}

// Add number and update median
void addNumber(int num) {
    if (maxSize == 0 || num <= getMaxHeapTop())
        insertMaxHeap(num);
    else
        insertMinHeap(num);

    rebalanceHeaps();

    double median = getMedian();
    insertedValues[count] = num;
    medians[count++] = median;

    printf("Current Median after inserting %d: %.2f\n", num, median);
}

int main() {
    char input[50];
    printf("=== Real-time Median Finder ===\n");

    while (1) {
        printf("\nEnter a number or type 'stop': ");
        scanf("%s", input);
        toLowerCase(input);

        if (strcmp(input, "stop") == 0)
            break;

        int num = atoi(input);
        addNumber(num);
    }

    printf("\n=== All Medians Computed ===\n");
    for (int i = 0; i < count; i++) {
        printf("After inserting %d: median is %.2f\n", insertedValues[i], medians[i]);
    }

    if (count > 0)
        printf("\nFinal Median: %.2f\n", medians[count - 1]);
    else
        printf("\nNo numbers entered.\n");

    return 0;
}