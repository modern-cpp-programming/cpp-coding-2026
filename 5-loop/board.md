
using Board = std::array<std::array<int, SIZE + 2>, SIZE + 2>;

int main() {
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
}