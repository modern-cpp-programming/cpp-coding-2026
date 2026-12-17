#include <cstddef>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>

struct Tight {
  Tight() = default;
  Tight(const Tight&) { std::cout << "  copy Tight\n"; }
  Tight(Tight&&) noexcept { std::cout << "  move Tight\n"; }
};

struct Loose {
  Loose() = default;
  Loose(const Loose&) { std::cout << "  copy Loose\n"; }
  Loose(Loose&&) { std::cout << "  move Loose\n"; }
};

template <class T>
void relocate(T& source) {
  std::allocator<T> allocator;
  T* slot = allocator.allocate(1);
  std::construct_at(slot, std::move_if_noexcept(source));
  std::destroy_at(slot);
  allocator.deallocate(slot, 1);
}

int main() {
  std::cout << "Tight: nothrow move constructible? "
            << std::is_nothrow_move_constructible_v<Tight> << '\n';
  Tight tight;
  relocate(tight);

  std::cout << "Loose: nothrow move constructible? "
            << std::is_nothrow_move_constructible_v<Loose> << '\n';
  Loose loose;
  relocate(loose);
  return 0;
}