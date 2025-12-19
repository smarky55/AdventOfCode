#pragma once
#include "Solution.h"
#include "common.h"

class Day7 : public Solution<Day7, 7> {
 public:
  struct Object {
    Object(const std::string& name) : name(name) {
    }
    virtual ~Object() = default;
    std::string name;
  };
  struct File : public Object {
    File(const std::string& name, size_t size) : Object(name), size(size) {
    }
    size_t size;
  };
  struct Dir : public Object {
    Dir(const std::string& name) : Object(name) {
    }
    std::vector<std::unique_ptr<Object>> children;
  };

  using DataT = Dir;

  static DataT parseInput(const std::string& input);
  static int runPart1(const DataT& data);
  static int runPart2(const DataT& data);

 private:
  static void parseFolder(std::vector<std::string>::const_iterator& instruction, std::vector<std::string>::const_iterator end, Dir& object);
};
