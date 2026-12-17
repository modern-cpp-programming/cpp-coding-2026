#include <iostream>

constexpr int LEN{5};

// int[]: int*
// void selection_sort(int* arr, int len);
void selection_sort(int arr[], int len);
int get_min_index(const int arr[], int begin, int end);
void swap(int left, int right);
void swap_val(int* left, int* right);
void print(const int arr[], int len);

int main() {
  int n{0};
  std::cin >> n;
  // malloc
  int* numbers{new int[n]};
  int *num{new int};

  if (n > 100) {
    std::cout << "too large";
    return 1;
  }


  for (int i{0}; i < n; i++) {
    numbers[i] = 2 * i;
  }

  // int numbers[LEN]{25, 78, 15, 23, 11};
  // numbers[2] = 20;
  // int num{10};

  // int numbers_2[LEN]{25, 78, 15, 23, 11};
  // numbers = numbers_2;

  print(numbers, LEN);
  // numbers: &numbers[0]: int*
  // (): function-calll operator
  selection_sort(&numbers[0], LEN);
  selection_sort(numbers, LEN);
  print(numbers, LEN);

  delete[] numbers;
  // delete[] numbers;
}

void selection_sort(int* arr, int len) {
  for (int i{0}; i < len; ++i) {
    int min_index{get_min_index(arr, i, len)};
    // swap(arr[i], arr[min_index]);
    // arr[i] <=> *(arr + i)
    // &arr[i] <=> &(*(arr + i)) <=> arr + i
    // swap_val(&arr[i], &arr[min_index]);
    swap_val(arr + i, arr + min_index);
  }
}

int get_min_index(const int* arr, int begin, int end) {
  int min{arr[begin]};
  int min_index{begin};
  for (int i{begin + 1}; i < end; ++i) {
    // arr[i] <=> *(arr + i) <=> *(i + arr) <=> i[arr]
    // p + i, p - i, p - q
    if (arr[i] < min) {
      min = arr[i];
      min_index = i;
    }
  }
  return min_index;
}

// int left{arr[i]}; int right{arr[min_index]};
void swap(int left, int right) {
  int temp{left};
  left = right;
  right = temp;
}

// int* left{&arr[i]};  int* right{arr[min_index]};
void swap_val(int* left, int* right) {
  int temp{*left};
  *left = *right;
  *right = temp;
}

void print(const int arr[], int len) {
  for (int i{0}; i < len; ++i) {
    std::cout << arr[i] << ' ';
  }
  std::cout << '\n';
}
