#include "net_message.h"
#include <iostream>

enum class TestEnum : int { A = 0, B = 1, C = 2 };
std::ostream &operator<<(std::ostream &os, TestEnum te) {
  switch (te) {
  case TestEnum::A:
    return os << "A";
  case TestEnum::B:
    return os << "B";
  case TestEnum::C:
    return os << "C";
  }
}

struct TestStruct {
  int a;
  float b;
  TestEnum c;
};
int main() {

  net::message<TestEnum> message;

  TestStruct a{1, 2.3f, TestEnum::C};
  double b{4.567};

  message << a << b;
  TestStruct oa{};
  double ob;

  message >> ob >> oa;
  std::cout << message << '\n';
  std::cout << "B: " << oa.a << ' ' << oa.b << ' ' << oa.c << '\n';
  std::cout << "A: " << ob << '\n';

  return 0;
}
