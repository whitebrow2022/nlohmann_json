#include "json.h"

//
#include <iostream>

struct Person {
  std::string name;
  std::string email;

  AUTO_SAFE_JSON_CONVERTER(Person, name, email);

  void Parse(const std::string& json_str) {
    auto json = SafeJson::Parse(json_str);
    json.template get_to<Person>(*this);
  }
};

int main() {
  constexpr const char kPersonJsonStr[] = R"(
{
  "name": "knief",
  "email": "knief@163.com"
}
)";
  Person person;
  person.Parse(kPersonJsonStr);

  std::cout << "src person json str: " << kPersonJsonStr;
  std::cout << "\n\n";
  std::cout << "person name: " << person.name << std::endl;
  std::cout << "person email: " << person.email << std::endl;

  return 0;
}
