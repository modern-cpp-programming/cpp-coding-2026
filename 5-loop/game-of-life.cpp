// File: game-of-life.cpp

#include <array>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

// The board is padded with a border of dead cells (width 1),
// so counting the neighbors of an inner cell never goes out of bounds.


int main() {
  constexpr int SIZE{6};
  using Board = std::array<std::array<int, SIZE + 2>, SIZE + 2>;

  // The initial pattern: two 2x2 blocks.
  Board old_board{{
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 1, 1, 0, 0, 0, 0}},
      {{0, 0, 1, 1, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 1, 1, 0, 0}},
      {{0, 0, 0, 0, 1, 1, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
      {{0, 0, 0, 0, 0, 0, 0, 0}},
  }};

  // Print the initial board.
  for (int row{1}; row <= SIZE; ++row) {
    for (int col{1}; col <= SIZE; ++col) {
      std::cout << (old_board[row][col] ? '*' : ' ') << ' ';
    }
    std::cout << '\n';
  }
  std::cout << '\n';

  std::this_thread::sleep_for(std::chrono::seconds(2));

  Board next_board;
  for (int i{0}; i < 10; i++) {
    std::system("cls");

    // compute the next board based on current board
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        // how many live neighbors of old_board[row][col]
        int neighbors{
          old_board[row - 1][col - 1] + old_board[row - 1][col] +
          old_board[row - 1][col + 1] + old_board[row][col - 1] +
          old_board[row][col + 1] + old_board[row + 1][col - 1] +
          old_board[row + 1][col] + old_board[row + 1][col + 1]};

        if (old_board[row][col]) {
          // if (neighbors == 2 || neighbors == 3) {
          //   next_board[row][col] = 1;
          // } else {
          //   next_board[row][col] = 0;
          // }

          next_board[row][col] = (neighbors == 2 || neighbors == 3);
        } else {
          next_board[row][col] = (neighbors == 3);
        }
      }
    }

    // print the new board
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        std::cout << (next_board[row][col] ? '*' : ' ') << ' ';
      }
      std::cout << '\n';
    }
    std::cout << '\n';
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Copy the new generation back to the old board.
    for (int row{1}; row <= SIZE; ++row) {
      for (int col{1}; col <= SIZE; ++col) {
        old_board[row][col] = next_board[row][col];
      }
    }
  }
}