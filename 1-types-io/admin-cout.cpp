// File: admin.cpp

#include <cmath>
#include <format>
#include <iostream>
#include <string>

int main() {
  std::string first_name{"Tayu"}; // firstName
  std::string last_name{"Lo"};   // lastName

  char gender{'M'}; // gender

  int birth_year{1954}; // birthYear
  int birth_month{7}; // birthMonth
  int birth_day{20}; // birthDay
  std::string weekday{"Tuesday"}; // weekday

  int cpp_score{40}; // cppScore
  int music_score{100}; // musicScore
  int medicine_score{80}; // medicineScore

  double mean{(cpp_score + music_score + medicine_score) / 3.0}; // mean
  double sd{std::sqrt((std::pow(cpp_score - mean, 2) + std::pow(music_score - mean, 2) + std::pow(medicine_score - mean, 2)) / 3.0)}; // sd

  int rank = 10;

  std::cout << std::format("{}\t{}\t{}\n", first_name, last_name, gender);
  std::cout << std::format("{}-{}-{}\t{:.3}\n", birth_month, birth_day, birth_year, weekday);
  std::cout << std::format("{:d}\t{:d}\t{}\n", cpp_score, music_score, medicine_score);
  std::cout << std::format("{:.1f}\t{:.2f}\n", mean, sd);
  std::cout << std::format("{}\n", rank);

  return 0;
}
