#include <iostream>
#include <string>
#include "email_validator.h"
using mentcare::isValidEmail;
static int total = 0, failed = 0;
#define EXPECT(expected, input) do { ++total; bool r = isValidEmail(input); \
  if (r != (expected)) { ++failed; std::cout << "  [FAIL] \"" << input << "\" expected " \
  << ((expected)?"true":"false") << " got " << (r?"true":"false") << "\n"; } } while (0)
int main() {
  // Cycle 1: basic structure
  EXPECT(true,  "user@example.com");
  EXPECT(false, "");
  EXPECT(false, "userexample.com");
  // Cycle 2: structural rules
  EXPECT(false, "@example.com");
  EXPECT(false, "user@");
  EXPECT(false, "a@@b.com");
  EXPECT(false, "user@example");
  EXPECT(false, "user name@example.com");
  // Cycle 3: dots, hyphens, TLD
  EXPECT(false, "user..name@example.com");
  EXPECT(false, ".user@example.com");
  EXPECT(false, "user.@example.com");
  EXPECT(false, "user@-example.com");
  EXPECT(false, "user@example..com");
  EXPECT(false, "user@example.c");
  EXPECT(true,  "user.name+tag@mail.hospital.org");
  EXPECT(true,  "dr-ali_1@clinic-01.example.ly");
  std::cout << (total - failed) << "/" << total << " tests passed\n";
  return failed ? 1 : 0;
}
