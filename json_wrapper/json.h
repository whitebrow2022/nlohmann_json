#pragma once

#include <exception>
#include <string>

//
#include "nlohmann/json.hpp"

namespace nlohmann_json {
using Value = nlohmann::json;

struct Safe {
  const nlohmann_json::Value& val;
  explicit Safe(const nlohmann_json::Value& v) : val(v) {}
  std::string Dump() {
    try {
      return val.dump();
    } catch (const std::exception& e) {
      return std::string();
    }
  }

  static nlohmann_json::Value Parse(const std::string& s) {
    try {
      return nlohmann_json::Value::parse(s);
    } catch (const std::exception& e) {
      return nlohmann_json::Value();
    }
  }
};

}  // namespace nlohmann_json

using SafeJson = nlohmann_json::Safe;

#define SAFE_JSON_FROM_WITH_DEFAULT(v1)                                              \
  try {                                                                              \
    if (nlohmann_json_j.is_object()) {                                               \
      nlohmann_json_t.v1 = nlohmann_json_j.value(#v1, nlohmann_json_default_obj.v1); \
    } else {                                                                         \
      nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                             \
    }                                                                                \
  } catch (const std::exception& e) {                                                \
    nlohmann_json_t.v1 = nlohmann_json_default_obj.v1;                               \
  }

#define AUTO_SAFE_JSON_CONVERTER(Type, ...)                                             \
  friend void to_json(nlohmann::json& nlohmann_json_j, const Type& nlohmann_json_t) {   \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(NLOHMANN_JSON_TO, __VA_ARGS__))            \
  }                                                                                     \
  friend void from_json(const nlohmann::json& nlohmann_json_j, Type& nlohmann_json_t) { \
    const Type nlohmann_json_default_obj{};                                             \
    NLOHMANN_JSON_EXPAND(NLOHMANN_JSON_PASTE(SAFE_JSON_FROM_WITH_DEFAULT, __VA_ARGS__)) \
  }

// disable all unsafe converters
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT
#undef NLOHMANN_DEFINE_TYPE_INTRUSIVE_ONLY_SERIALIZE
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT
#undef NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_ONLY_SERIALIZE
