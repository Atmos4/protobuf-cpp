#include <google/protobuf/util/json_util.h>
#include <iostream>

#include "person.pb.h"

int main() {
  example::Person person;
  person.set_name("Alice");
  person.set_age(NAN);
  person.add_email("alice@example.com");
  person.add_email("alice@work.com");

  // json
  std::string json;
  auto status = google::protobuf::util::MessageToJsonString(person, &json);
  if (!status.ok()) {
    std::cout << status.message() << "\n";
  }

  std::cout << json << "\n";

  // Serialize
  std::string data;
  if (!person.SerializeToString(&data)) {
    std::cerr << "Failed to serialize\n";
    return 1;
  }

  // Deserialize
  example::Person copy;
  if (!copy.ParseFromString(data)) {
    std::cerr << "Failed to parse\n";
    return 1;
  }

  std::cout << "Name: " << copy.name() << "\n";
  std::cout << "Age: " << copy.age() << "\n";
  std::cout << "Emails:\n";
  for (const auto &e : copy.email()) {
    std::cout << "  - " << e << "\n";
  }

  return 0;
}
